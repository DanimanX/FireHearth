#include "text_patch.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

static bool read_u16_le(FILE* f, uint16_t& out) {
    uint8_t b[2];
    if (std::fread(b, 1, 2, f) != 2) return false;
    out = (uint16_t)(b[0] | (b[1] << 8));
    return true;
}

static bool read_u32_le(FILE* f, uint32_t& out) {
    uint8_t b[4];
    if (std::fread(b, 1, 4, f) != 4) return false;
    out = (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return true;
}

std::string TextPatch::normalize_path(const char* path) {
    if (!path || !*path) return {};
    std::string s(path);
    while (!s.empty() && (s.front() == '/' || s.front() == '\\')) s.erase(s.begin());
    const size_t semi = s.find(';');
    if (semi != std::string::npos) s.resize(semi);
    for (char& c : s) {
        if (c == '\\') c = '/';
        else c = (char)std::toupper((unsigned char)c);
    }
    return s;
}

bool TextPatch::load_file(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;

    char magic[4];
    uint32_t version = 0, file_count = 0;
    if (std::fread(magic, 1, 4, f) != 4 || std::memcmp(magic, "FHLP", 4) != 0 ||
        !read_u32_le(f, version) || version != 1 || !read_u32_le(f, file_count)) {
        std::fclose(f);
        return false;
    }

    std::unordered_map<std::string, FilePatch> parsed;
    parsed.reserve(file_count);
    for (uint32_t i = 0; i < file_count; i++) {
        uint16_t plen = 0;
        if (!read_u16_le(f, plen) || plen == 0 || plen > 256) { std::fclose(f); return false; }
        std::string fpath(plen, '\0');
        if (std::fread(fpath.data(), 1, plen, f) != plen) { std::fclose(f); return false; }
        FilePatch fp;
        uint32_t scount = 0;
        if (!read_u32_le(f, fp.new_size) || !read_u32_le(f, scount)) { std::fclose(f); return false; }
        fp.spans.resize(scount);
        for (uint32_t s = 0; s < scount; s++) {
            uint32_t off = 0, len = 0;
            if (!read_u32_le(f, off) || !read_u32_le(f, len)) { std::fclose(f); return false; }
            fp.spans[s].offset = off;
            fp.spans[s].data.resize(len);
            if (len > 0 && std::fread(fp.spans[s].data.data(), 1, len, f) != len) { std::fclose(f); return false; }
        }
        parsed.emplace(normalize_path(fpath.c_str()), std::move(fp));
    }
    std::fclose(f);
    files_ = std::move(parsed);
    boot_orig_captured_ = false;
    boot_applied_ = false;
    return !files_.empty();
}

bool TextPatch::load(const std::vector<std::string>& search_dirs, const char* filename) {
    if (!filename || !*filename) return false;
    std::error_code ec;
    for (const std::string& dir : search_dirs) {
        const fs::path cand = fs::path(dir) / filename;
        if (fs::is_regular_file(cand, ec) && load_file(cand.string())) {
            return true;
        }
    }
    return false;
}

void TextPatch::bind_disc(disc_t* disc) {
    lba_map_.clear();
    if (!disc || files_.empty()) return;
    lba_map_.reserve(files_.size());
    for (const auto& kv : files_) {
        if (kv.first == "0") continue;  // boot program is patched directly in HWRAM
        uint32_t lba = 0, orig_sz = 0;
        if (disc_find(disc, kv.first.c_str(), &lba, &orig_sz) == 0) {
            LbaEntry e;
            e.start_lba = lba;
            e.orig_secs = (orig_sz + 2047u) / 2048u;
            e.new_secs = (kv.second.new_size + 2047u) / 2048u;
            e.patch = &kv.second;
            lba_map_.push_back(e);
        }
    }
    std::sort(lba_map_.begin(), lba_map_.end(),
              [](const LbaEntry& a, const LbaEntry& b) { return a.start_lba < b.start_lba; });
}

uint32_t TextPatch::patched_size(const char* iso_path, uint32_t orig_size) const {
    if (!enabled || files_.empty() || !iso_path || !*iso_path) return orig_size;
    auto it = files_.find(normalize_path(iso_path));
    if (it == files_.end()) return orig_size;
    return it->second.new_size;
}

void TextPatch::patch_sector(uint32_t play_start_lba, uint32_t read_lba, uint8_t* buf, uint32_t len) const {
    if (!enabled || lba_map_.empty() || !buf || len == 0) return;

    // Binary search for the last entry with start_lba <= read_lba.
    auto it = std::upper_bound(
        lba_map_.begin(), lba_map_.end(), read_lba,
        [](uint32_t v, const LbaEntry& e) { return v < e.start_lba; });
    const LbaEntry* match = nullptr;
    if (it != lba_map_.begin()) {
        --it;
        if (read_lba < it->start_lba + it->orig_secs) {
            match = &(*it);
        } else if (play_start_lba == it->start_lba && read_lba < it->start_lba + it->new_secs) {
            // Extra tail sector(s) when a patched file grew slightly past its original sector count.
            match = &(*it);
        }
    }
    if (!match || !match->patch) return;

    const FilePatch& fp = *match->patch;
    const uint32_t file_off = (read_lba - match->start_lba) * 2048u;
    const uint32_t sec_end = file_off + len;

    // Zero any tail bytes past the patched file size so extra sectors don't leak adjacent disc data.
    if (fp.new_size < sec_end) {
        const uint32_t zstart = fp.new_size > file_off ? fp.new_size - file_off : 0;
        if (zstart < len) std::memset(buf + zstart, 0, len - zstart);
    }

    // Spans are sorted by ascending offset.
    for (const Span& sp : fp.spans) {
        if (sp.offset >= sec_end) break;
        const uint32_t sp_end = sp.offset + (uint32_t)sp.data.size();
        if (sp_end <= file_off) continue;
        const uint32_t lo = std::max(file_off, sp.offset);
        const uint32_t hi = std::min(sec_end, sp_end);
        std::memcpy(buf + (lo - file_off), sp.data.data() + (lo - sp.offset), hi - lo);
    }
}

void TextPatch::apply_boot_ram(uint8_t* wram_hi, uint32_t boot_off, uint32_t boot_size, bool enable) {
    if (!wram_hi || files_.empty()) return;
    auto it = files_.find("0");
    if (it == files_.end()) return;
    FilePatch& fp = it->second;

    if (!boot_orig_captured_) {
        for (Span& sp : fp.spans) {
            if (sp.offset + sp.data.size() > boot_size) continue;
            sp.orig.resize(sp.data.size());
            std::memcpy(sp.orig.data(), wram_hi + boot_off + sp.offset, sp.data.size());
        }
        boot_orig_captured_ = true;
    }

    if (enable == boot_applied_) return;
    for (const Span& sp : fp.spans) {
        if (sp.offset + sp.data.size() > boot_size) continue;
        const auto& src = enable ? sp.data : sp.orig;
        if (!src.empty()) {
            std::memcpy(wram_hi + boot_off + sp.offset, src.data(), src.size());
        }
    }
    boot_applied_ = enable;
}
