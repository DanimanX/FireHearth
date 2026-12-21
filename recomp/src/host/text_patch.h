#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

extern "C" {
#include "disc.h"
}

// In-memory span-delta text & font patch loader ("FHLP" v1, e.g. assets/lang/pt_br.fhp).
// Applies translated text/script/font spans on top of the user's USA/Undub disc without
// shipping any original game assets.
class TextPatch {
public:
    bool enabled = false;

    bool load(const std::vector<std::string>& search_dirs, const char* filename);
    bool loaded() const { return !files_.empty(); }

    // Resolve ISO9660 LBAs for all patched files on the user's disc so raw FAD reads match
    // regardless of current CD block directory state.
    void bind_disc(disc_t* disc);

    // Return patched file size when enabled and path is in the patch, else orig_size.
    uint32_t patched_size(const char* iso_path, uint32_t orig_size) const;

    // Overlay any patched spans overlapping the 2048-byte sector at read_lba into buf.
    void patch_sector(uint32_t play_start_lba, uint32_t read_lba, uint8_t* buf, uint32_t len) const;

    // Live-patch or restore boot binary ("0") strings & accented font glyphs in HWRAM.
    void apply_boot_ram(uint8_t* wram_hi, uint32_t boot_off, uint32_t boot_size, bool enable);
    void reset_boot_state() { boot_orig_captured_ = false; boot_applied_ = false; }

private:
    struct Span {
        uint32_t offset = 0;
        std::vector<uint8_t> data;
        std::vector<uint8_t> orig;  // lazily captured for live HWRAM toggle ("0")
    };
    struct FilePatch {
        uint32_t new_size = 0;
        std::vector<Span> spans;
    };
    struct LbaEntry {
        uint32_t start_lba = 0;
        uint32_t orig_secs = 0;
        uint32_t new_secs = 0;
        const FilePatch* patch = nullptr;
    };

    static std::string normalize_path(const char* path);
    bool load_file(const std::string& path);

    std::unordered_map<std::string, FilePatch> files_;
    std::vector<LbaEntry> lba_map_;
    bool boot_orig_captured_ = false;
    bool boot_applied_ = false;
};
