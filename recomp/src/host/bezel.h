#pragma once
#include "sdl_compat.h"
#include "telemetry.h"
#include <string>
#include <vector>

struct BezelConfig {
    bool enabled = true;
    bool anim = true;       // gems, magic circles, particles
    bool hud = true;        // gems follow HP when telemetry is valid
    int scanlines = 0;      // 0 = Off, 1 = Subtle, 2 = Strong
};

struct BezelCircle { float x, y, r; };
struct BezelRect { float x0, y0, x1, y1; };

// Layout read from the .ini next to the artwork. Coordinates are in image pixels.
struct BezelLayout {
    std::string image;
    int img_w = 0, img_h = 0;
    BezelRect window{0, 0, 0, 0};
    BezelCircle gem[3]{};                 // Hikaru, Umi, Fuu
    std::vector<BezelCircle> circles;
    BezelRect embers{0, 0, 0, 0}, sparkles{0, 0, 0, 0};
    bool load(const std::string& ini_path);
};

// 16:9 illustrated Magic Knight Rayearth bezel: the artwork is drawn behind the game, the
// game goes 4:3 into the artwork's screen opening, and light effects are added on top.
class BezelRenderer {
public:
    BezelRenderer() = default;
    ~BezelRenderer();
    BezelRenderer(const BezelRenderer&) = delete;
    BezelRenderer& operator=(const BezelRenderer&) = delete;

    // Searches assets/bezel/<name>.ini in the given directories. Returns false if missing;
    // the host then runs without a bezel.
    bool load(const std::vector<std::string>& dirs, const char* name);
    bool loaded() const { return !pixels_.empty(); }

    bool is_active(int out_w, int out_h, const BezelConfig& cfg) const;

    // Where the 4:3 game goes, in output pixels (whole output when the bezel is not active).
    SDL_FRect compute_game_rect(int out_w, int out_h, const BezelConfig& cfg) const;

    // Draws the artwork; call before the game texture.
    void render_back(SDL_Renderer* ren, int out_w, int out_h, const BezelConfig& cfg);
    // Draws the light effects; call after the game texture.
    void render_front(SDL_Renderer* ren, int out_w, int out_h, const GameTelemetry& tel,
                      const BezelConfig& cfg, float time_s);

    void release();

private:
    BezelLayout lay_;
    std::vector<uint8_t> pixels_;         // RGBA artwork, kept so textures can be rebuilt
    SDL_Texture* art_tex_ = nullptr;
    SDL_Texture* glow_tex_ = nullptr;     // soft radial dot
    SDL_Texture* ring_tex_ = nullptr;     // soft ring
    SDL_Renderer* owner_ = nullptr;

    void ensure_textures(SDL_Renderer* ren);
    // Image -> output transform (artwork letterboxed into the output, aspect kept).
    void art_rect(int out_w, int out_h, float& s, float& ox, float& oy) const;
};

// CRT scanlines over the game rectangle; `lines` = source lines of the picture.
void draw_scanlines(SDL_Renderer* ren, const SDL_FRect& r, int lines, int strength);
