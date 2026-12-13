#include "bezel.h"
#include "image.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static constexpr float kPi = 3.14159265358979323846f;

// ------------------------------------------------------------------------------ layout

static bool parse_floats(const char* v, float* out, int n) {
    for (int i = 0; i < n; i++) {
        char* end;
        out[i] = std::strtof(v, &end);
        if (end == v) return false;
        v = end;
        while (*v == ',' || *v == ' ') v++;
    }
    return true;
}

bool BezelLayout::load(const std::string& ini_path) {
    FILE* f = std::fopen(ini_path.c_str(), "r");
    if (!f) return false;
    char line[512];
    bool have_window = false;
    while (std::fgets(line, sizeof line, f)) {
        char* eq = std::strchr(line, '=');
        if (line[0] == '#' || !eq) continue;
        *eq = 0;
        char* v = eq + 1;
        v[std::strcspn(v, "\r\n")] = 0;
        const std::string k = line;
        float a[4];
        if (k == "image") image = v;
        else if (k == "window" && parse_floats(v, a, 4)) { window = {a[0], a[1], a[2] + 1, a[3] + 1}; have_window = true; }
        else if (k == "gem.hikaru" && parse_floats(v, a, 3)) gem[0] = {a[0], a[1], a[2]};
        else if (k == "gem.umi" && parse_floats(v, a, 3)) gem[1] = {a[0], a[1], a[2]};
        else if (k == "gem.fuu" && parse_floats(v, a, 3)) gem[2] = {a[0], a[1], a[2]};
        else if (k == "circle" && parse_floats(v, a, 3)) circles.push_back({a[0], a[1], a[2]});
        else if (k == "embers" && parse_floats(v, a, 4)) embers = {a[0], a[1], a[2], a[3]};
        else if (k == "sparkles" && parse_floats(v, a, 4)) sparkles = {a[0], a[1], a[2], a[3]};
    }
    std::fclose(f);
    return have_window && !image.empty();
}

// ---------------------------------------------------------------------------- renderer

BezelRenderer::~BezelRenderer() { release(); }

void BezelRenderer::release() {
    if (art_tex_) { SDL_DestroyTexture(art_tex_); art_tex_ = nullptr; }
    if (glow_tex_) { SDL_DestroyTexture(glow_tex_); glow_tex_ = nullptr; }
    if (ring_tex_) { SDL_DestroyTexture(ring_tex_); ring_tex_ = nullptr; }
    owner_ = nullptr;
}

bool BezelRenderer::load(const std::vector<std::string>& dirs, const char* name) {
    for (const std::string& d : dirs) {
        const std::string base = d.empty() ? std::string() : d + "/";
        BezelLayout lay;
        if (!lay.load(base + name + ".ini")) continue;
        int w = 0, h = 0;
        uint8_t* px = fh_image_load((base + lay.image).c_str(), &w, &h);
        if (!px) {
            std::fprintf(stderr, "bezel: cannot decode %s%s\n", base.c_str(), lay.image.c_str());
            continue;
        }
        pixels_.assign(px, px + (size_t)w * h * 4);
        fh_image_free(px);
        lay.img_w = w;
        lay.img_h = h;
        lay_ = lay;
        release();
        return true;
    }
    return false;
}

bool BezelRenderer::is_active(int out_w, int out_h, const BezelConfig& cfg) const {
    if (!cfg.enabled || !loaded() || out_w <= 0 || out_h <= 0) return false;
    return (float)out_w / (float)out_h >= 1.48f;   // a 4:3 or 16:10-ish window shows the game alone
}

void BezelRenderer::art_rect(int out_w, int out_h, float& s, float& ox, float& oy) const {
    s = std::min((float)out_w / (float)lay_.img_w, (float)out_h / (float)lay_.img_h);
    ox = ((float)out_w - (float)lay_.img_w * s) * 0.5f;
    oy = ((float)out_h - (float)lay_.img_h * s) * 0.5f;
}

SDL_FRect BezelRenderer::compute_game_rect(int out_w, int out_h, const BezelConfig& cfg) const {
    if (!is_active(out_w, out_h, cfg)) return SDL_FRect{0, 0, (float)out_w, (float)out_h};
    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);
    const float wx = ox + lay_.window.x0 * s, wy = oy + lay_.window.y0 * s;
    const float ww = (lay_.window.x1 - lay_.window.x0) * s, wh = (lay_.window.y1 - lay_.window.y0) * s;
    float gw = ww, gh = ww * 0.75f;
    if (gh > wh) { gh = wh; gw = wh * (4.0f / 3.0f); }
    return SDL_FRect{std::floor(wx + (ww - gw) * 0.5f), std::floor(wy + (wh - gh) * 0.5f), std::floor(gw), std::floor(gh)};
}

void BezelRenderer::ensure_textures(SDL_Renderer* ren) {
    if (owner_ == ren && art_tex_) return;
    release();
    owner_ = ren;
    art_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, lay_.img_w, lay_.img_h);
    if (art_tex_) {
        SDL_UpdateTexture(art_tex_, nullptr, pixels_.data(), lay_.img_w * 4);
        SDL_SetTextureScaleMode(art_tex_, SDL_SCALEMODE_LINEAR);
    }
    // Procedural light sprites, white with alpha so SDL_SetTextureColorMod tints them.
    const int n = 128;
    std::vector<uint8_t> glow((size_t)n * n * 4), ring((size_t)n * n * 4);
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++) {
            const float dx = ((float)x + 0.5f) / (n * 0.5f) - 1.0f, dy = ((float)y + 0.5f) / (n * 0.5f) - 1.0f;
            const float d = std::sqrt(dx * dx + dy * dy);
            const float g = std::max(0.0f, 1.0f - d);
            const float ga = g * g;
            const float rd = (d - 0.86f) / 0.07f;           // thin ring at 86% of the radius
            const float ra = d < 1.0f ? std::exp(-rd * rd) + 0.18f * std::max(0.0f, 1.0f - std::fabs(d - 0.62f) / 0.03f) : 0.0f;
            uint8_t* gp = &glow[((size_t)y * n + x) * 4];
            uint8_t* rp = &ring[((size_t)y * n + x) * 4];
            gp[0] = gp[1] = gp[2] = 255; gp[3] = (uint8_t)std::min(255.0f, ga * 255.0f);
            rp[0] = rp[1] = rp[2] = 255; rp[3] = (uint8_t)std::min(255.0f, ra * 255.0f);
        }
    glow_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, n, n);
    ring_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, n, n);
    for (SDL_Texture* t : {glow_tex_, ring_tex_}) if (t) {
        SDL_UpdateTexture(t, nullptr, t == glow_tex_ ? glow.data() : ring.data(), n * 4);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_ADD);
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    }
}

void BezelRenderer::render_back(SDL_Renderer* ren, int out_w, int out_h, const BezelConfig& cfg) {
    if (!is_active(out_w, out_h, cfg)) return;
    ensure_textures(ren);
    if (!art_tex_) return;
    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);
    SDL_FRect d{ox, oy, (float)lay_.img_w * s, (float)lay_.img_h * s};
    SDL_RenderTexture(ren, art_tex_, nullptr, &d);
}

// Deterministic pseudo-random in [0,1) for particle i, channel c.
static float hash01(int i, int c) {
    uint32_t h = (uint32_t)i * 0x9E3779B1u ^ (uint32_t)c * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
    return (float)(h & 0xFFFFFF) / 16777216.0f;
}

void BezelRenderer::render_front(SDL_Renderer* ren, int out_w, int out_h, const GameTelemetry& tel,
                                 const BezelConfig& cfg, float t) {
    if (!is_active(out_w, out_h, cfg) || !cfg.anim) return;
    ensure_textures(ren);
    if (!glow_tex_ || !ring_tex_) return;
    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);
    auto blit = [&](SDL_Texture* tex, float x, float y, float r, uint8_t cr, uint8_t cg, uint8_t cb, float a) {
        if (a <= 0.004f || r <= 0.0f) return;
        SDL_SetTextureColorMod(tex, cr, cg, cb);
        SDL_SetTextureAlphaMod(tex, (uint8_t)std::min(255.0f, a * 255.0f));
        SDL_FRect d{ox + (x - r) * s, oy + (y - r) * s, 2 * r * s, 2 * r * s};
        SDL_RenderTexture(ren, tex, nullptr, &d);
    };

    // Magic circles: slow breathing, phase-shifted per circle; a strong flare while a spell is cast.
    const bool casting = tel.valid && tel.casting >= 0;
    for (size_t i = 0; i < lay_.circles.size(); i++) {
        const BezelCircle& c = lay_.circles[i];
        const bool right = c.x > (float)lay_.img_w * 0.5f;
        const float breathe = 0.5f + 0.5f * std::sin(t * 0.9f + (float)i * 1.7f);
        float a = 0.10f + 0.16f * breathe + (casting ? 0.45f : 0.0f);
        if (right) blit(ring_tex_, c.x, c.y, c.r * 1.04f, 120, 200, 255, a);
        else       blit(ring_tex_, c.x, c.y, c.r * 1.04f, 255, 170, 70, a);
        blit(glow_tex_, c.x, c.y, c.r * 0.9f, right ? 90 : 255, right ? 160 : 120, right ? 255 : 40, a * 0.35f);
    }

    // Gems: Hikaru red, Umi blue, Fuu green. Brightness follows HP when the HUD has telemetry;
    // under 25% HP the gem blinks as a warning; a ring shows MP (see telemetry.h).
    static const uint8_t kGemCol[3][3] = {{255, 60, 40}, {70, 150, 255}, {60, 255, 120}};
    for (int k = 0; k < 3; k++) {
        const BezelCircle& g = lay_.gem[k];
        if (g.r <= 0) continue;
        const float frac = cfg.hud ? tel.hp_frac(k) : 1.0f;
        const float pulse = 0.5f + 0.5f * std::sin(t * 2.2f + (float)k * 2.1f);
        float a = (0.25f + 0.35f * pulse) * (0.25f + 0.75f * frac);
        if (cfg.hud && tel.valid && frac < 0.25f) a = (std::fmod(t, 0.6f) < 0.3f) ? 0.9f : 0.08f;
        if (cfg.hud && tel.valid && tel.casting == k) a = std::min(1.0f, a + 0.5f);
        blit(glow_tex_, g.x, g.y, g.r * 3.2f, kGemCol[k][0], kGemCol[k][1], kGemCol[k][2], a * 0.55f);
        blit(glow_tex_, g.x, g.y, g.r * 1.3f, 255, 255, 255, a * 0.35f);
        if (cfg.hud && tel.valid) {
            // MP: a ring around the gem, bright when full, fading as the knight's MP is spent.
            const float mp = tel.mp_frac(k);
            blit(ring_tex_, g.x, g.y, g.r * 1.9f, 150, 200, 255, (0.12f + 0.55f * mp) * (0.8f + 0.2f * pulse));
            // The knight being played wears a steady halo; a cast makes her ring flare.
            if (tel.active == k) blit(ring_tex_, g.x, g.y, g.r * 2.5f, kGemCol[k][0], kGemCol[k][1], kGemCol[k][2], 0.45f);
            if (tel.casting == k) {
                // the flare grows with the spell's cost (her strongest spells cost the most)
                const int s = tel.cast_spell;
                const float big = s >= 0 ? std::min(1.0f, (float)tel.spell_cost[k][s] / 10.0f) : 0.3f;
                const float ph = std::fmod(t * 2.0f, 1.0f);
                blit(ring_tex_, g.x, g.y, g.r * (2.2f + (0.8f + 1.4f * big) * ph), 255, 255, 255, (0.6f + 0.4f * big) * (1.0f - ph));
            }
            // Spells: one spark per spell learned around the gem, above it; the selected one is
            // larger, and a spell she has not the MP for is dim.
            for (int sp = 0; sp < tel.spells[k] && sp < 3; sp++) {
                const float ang = -kPi * 0.5f + ((float)sp - 1.0f) * 0.55f;
                const float sx = g.x + std::cos(ang) * g.r * 2.6f, sy = g.y + std::sin(ang) * g.r * 2.6f;
                const bool sel = tel.spell_sel[k] == sp, can = tel.mp[k] >= tel.spell_cost[k][sp];
                const float sa = (can ? 0.85f : 0.25f) * (sel ? 1.0f : 0.7f);
                blit(glow_tex_, sx, sy, g.r * (sel ? 1.3f : 0.9f), kGemCol[k][0], kGemCol[k][1], kGemCol[k][2], sa);
                blit(glow_tex_, sx, sy, g.r * (sel ? 0.75f : 0.5f), 255, 235, 170, std::min(1.0f, sa * 1.3f));
                blit(glow_tex_, sx, sy, g.r * (sel ? 0.35f : 0.22f), 255, 255, 255, std::min(1.0f, sa * 1.3f));
            }
        }
        // A glint that sweeps the gem every few seconds.
        const float gl = std::fmod(t + (float)k * 1.3f, 4.0f);
        if (gl < 0.35f) blit(glow_tex_, g.x - g.r * 0.35f, g.y - g.r * 0.4f, g.r * 0.7f, 255, 255, 255, std::sin(gl / 0.35f * kPi));
    }

    // Embers rising along Hikaru's flame.
    const BezelRect& e = lay_.embers;
    if (e.x1 > e.x0) {
        for (int i = 0; i < 26; i++) {
            const float speed = 60.0f + 90.0f * hash01(i, 0);
            const float span = e.y1 - e.y0;
            const float life = std::fmod(t * speed + hash01(i, 1) * span, span);
            const float y = e.y1 - life;
            const float x = e.x0 + (e.x1 - e.x0) * hash01(i, 2) + 22.0f * std::sin(t * 1.5f + (float)i);
            const float fade = std::sin(life / span * kPi);
            blit(glow_tex_, x, y, 7.0f + 8.0f * hash01(i, 3), 255, 140 + (uint8_t)(80 * hash01(i, 4)), 40, 0.85f * fade);
        }
    }
    // Water and wind sparkles drifting on the right.
    const BezelRect& sp = lay_.sparkles;
    if (sp.x1 > sp.x0) {
        for (int i = 0; i < 22; i++) {
            const float span = sp.y1 - sp.y0;
            const float life = std::fmod(t * (25.0f + 35.0f * hash01(i, 5)) + hash01(i, 6) * span, span);
            const float y = sp.y0 + life;
            const float x = sp.x0 + (sp.x1 - sp.x0) * hash01(i, 7) + 30.0f * std::sin(t * 0.8f + (float)i * 0.7f);
            const float tw = 0.5f + 0.5f * std::sin(t * 5.0f + (float)i * 3.1f);
            const bool blue = (i & 1) == 0;
            blit(glow_tex_, x, y, 6.0f + 6.0f * hash01(i, 8), blue ? 120 : 130, blue ? 190 : 255, blue ? 255 : 160,
                 0.75f * tw * std::sin(life / span * kPi));
        }
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

void draw_scanlines(SDL_Renderer* ren, const SDL_FRect& r, int lines, int strength) {
    if (strength <= 0 || lines <= 0) return;
    const float lh = r.h / (float)lines;
    if (lh < 2.0f) return;                            // not enough output pixels per line to show a gap
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, strength == 1 ? 70 : 140);
    const float gap = std::max(1.0f, std::floor(lh * 0.4f));
    for (int i = 0; i < lines; i++) {
        SDL_FRect g{r.x, std::floor(r.y + (float)(i + 1) * lh - gap), r.w, gap};
        SDL_RenderFillRect(ren, &g);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}
