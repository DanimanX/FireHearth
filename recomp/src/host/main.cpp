// FireHearth recomp host: Magic Knight Rayearth (Saturn) running as native code.
// Window, input, settings, in-game menu and the illustrated 16:9 bezel. The Saturn machine
// (SH-2 recompiled code + interpreter fallback, VDP1/VDP2 renderers, SCSP, CD HLE) plugs in
// behind this; until it does, the game area shows a test card.
#define RG_SDL_MAIN 1
#include "sdl_compat.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>
extern "C" {
#include "disc.h"
#include "native.h"
#include "saturn.h"
#include "saturn_video.h"
}
#include "bezel.h"
#include "menu.h"
#include "settings.h"
#include "telemetry.h"
#ifndef FH_VERSION
#define FH_VERSION "dev"
#endif

namespace fs = std::filesystem;

static const char* const kNotice =
    "FireHearth recompiles the program of Magic Knight Rayearth (Sega Saturn, USA). It does NOT include the game:\n"
    "you need your own original disc, dumped to a .cue/.bin (or .iso) image, and must supply it yourself.\n"
    "Nothing derived from the disc is shipped; do not redistribute disc images.\n";

static bool has_ext(const std::string& p, const char* ext) {
    if (p.size() < std::strlen(ext)) return false;
    std::string tail = p.substr(p.size() - std::strlen(ext));
    for (char& c : tail) c = (char)std::tolower((unsigned char)c);
    return tail == ext;
}

static std::string find_disc(const Settings& st, int argc, char** argv) {
    for (int i = 1; i < argc; i++)
        if (argv[i][0] != '-' && (has_ext(argv[i], ".cue") || has_ext(argv[i], ".iso"))) return argv[i];
    if (!st.disc.empty()) return st.disc;
    for (const char* dir : {".", "disc", "roms"}) {
        std::error_code ec;
        for (const auto& e : fs::directory_iterator(dir, ec))
            if (e.is_regular_file() && has_ext(e.path().string(), ".cue")) return e.path().string();
    }
    return "";
}

static std::vector<std::string> asset_dirs(const char* argv0) {
    std::vector<std::string> d = {"assets/bezel"};
    fs::path exe = fs::path(argv0).parent_path();
    if (!exe.empty()) d.push_back((exe / "assets/bezel").string());
#ifdef FH_ASSET_DIR
    d.push_back(std::string(FH_ASSET_DIR) + "/bezel");
#endif
    return d;
}

// Opens the disc, checks it is the build this recompilation targets and prints what it found.
static bool open_disc(disc_t& d, const std::string& path, bool verbose) {
    char err[512];
    if (disc_open(&d, path.c_str(), err, sizeof err)) {
        std::fprintf(stderr, "FireHearth: %s\n", err);
        return false;
    }
    char name[64];
    uint32_t lba = 0, size = 0;
    if (disc_boot_file(&d, name, sizeof name, &lba, &size)) {
        std::fprintf(stderr, "FireHearth: %s has no boot executable\n", path.c_str());
        disc_close(&d);
        return false;
    }
    uint8_t* boot = disc_load(&d, lba, size);
    const uint32_t crc = boot ? disc_crc32(boot, size) : 0;
    std::free(boot);
    if (verbose) {
        std::printf("disc: %s\n  %s %s %s area %s \"%s\"\n  tracks: %d (", path.c_str(), d.ip.product, d.ip.version,
                    d.ip.date, d.ip.area, d.ip.title, d.ntracks);
        int audio = 0;
        for (int i = 0; i < d.ntracks; i++) audio += d.track[i].audio;
        std::printf("1 data, %d CD-DA)\n  boot: %s, %u bytes, crc32 %08x\n", audio, name, size, crc);
    }
    if (crc != DISC_BOOT_CRC32_USA) {
        std::fprintf(stderr, "FireHearth: this disc's program (crc32 %08x) is not the USA release (T-12706H) the\n"
                             "recompiled code was built from. Only that version is supported.\n", crc);
        disc_close(&d);
        return false;
    }
    return true;
}

static SDL_FRect plain_game_rect(int ow, int oh, int aspect) {
    if (aspect == 2) return SDL_FRect{0, 0, (float)ow, (float)oh};
    float h = (float)oh, w = h * 4.0f / 3.0f;
    if (w > (float)ow) { w = (float)ow; h = w * 0.75f; }
    if (aspect == 1) {                        // whole multiples of the 224 source lines
        const int n = std::max(1, (int)(h / SAT_HEIGHT));
        h = (float)(n * SAT_HEIGHT);
        w = h * 4.0f / 3.0f;
    }
    return SDL_FRect{std::floor(((float)ow - w) * 0.5f), std::floor(((float)oh - h) * 0.5f), w, h};
}

// Renders one complete output picture: bezel art, game, bezel effects, scanlines, overlays.
struct Frame {
    BezelRenderer bezel;
    SDL_Texture* game = nullptr;
    int gw = SAT_WIDTH, gh = SAT_HEIGHT;      // size of the current game picture
    int tex_w = 0, tex_h = 0;
    bool live = false;                        // a machine is supplying pictures
    std::vector<uint32_t> px = std::vector<uint32_t>((size_t)SAT_WIDTH * SAT_HEIGHT);

    // Latest picture from the VDP2 (0x00RRGGBB, w x h).
    void set_picture(const uint32_t* src, int w, int h) {
        if (!src || w <= 0 || h <= 0) return;
        gw = w; gh = h; live = true;
        px.resize((size_t)w * h);
        for (size_t i = 0; i < px.size(); i++) px[i] = 0xFF000000u | src[i];
    }

    void draw(SDL_Renderer* ren, int ow, int oh, const Settings& st, const GameTelemetry& tel, float t) {
        if (!live && !game) sat_test_card(px.data());
        if (!game || tex_w != gw || tex_h != gh) {
            if (game) SDL_DestroyTexture(game);
            game = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, gw, gh);
            tex_w = gw; tex_h = gh;
        }
        SDL_SetTextureScaleMode(game, st.linear ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
        SDL_UpdateTexture(game, nullptr, px.data(), gw * 4);

        BezelConfig bc;
        bc.enabled = st.bezel; bc.anim = st.bezel_anim; bc.hud = st.bezel_hud; bc.scanlines = st.scanlines;
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);
        SDL_FRect dst = bezel.is_active(ow, oh, bc) ? bezel.compute_game_rect(ow, oh, bc) : plain_game_rect(ow, oh, st.aspect);
        bezel.render_back(ren, ow, oh, bc);
        SDL_RenderTexture(ren, game, nullptr, &dst);
        draw_scanlines(ren, dst, gh, st.scanlines);
        bezel.render_front(ren, ow, oh, tel, bc, t);
        if (live) return;

        // Without a machine (bezel preview): caption inside the game area.
        const int k = std::max(1, (int)(dst.h / 240.0f));
        SDL_SetRenderScale(ren, (float)k, (float)k);
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        const char* msg = "Bezel preview: no game running";
        SDL_RenderDebugText(ren, (dst.x + dst.w * 0.5f) / (float)k - 4.0f * (float)std::strlen(msg),
                            (dst.y + dst.h * 0.88f) / (float)k, msg);
        SDL_SetRenderScale(ren, 1.0f, 1.0f);
    }
    void release() {
        if (game) { SDL_DestroyTexture(game); game = nullptr; }
        bezel.release();
    }
};

// Saturn standard pad word (active low): keyboard and every connected gamepad, OR-ed together.
// Keyboard: arrows, Enter=Start, Z/X/C = A/B/C, A/S/D = X/Y/Z, Q/W = L/R.
static uint16_t read_pad(const std::vector<SDL_Gamepad*>& pads) {
    enum : uint16_t { RIGHT = 0x8000, LEFT = 0x4000, DOWN = 0x2000, UP = 0x1000, START = 0x0800, A = 0x0400,
                      C = 0x0200, B = 0x0100, R = 0x0080, X = 0x0040, Y = 0x0020, Z = 0x0010, L = 0x0008 };
    uint16_t on = 0;
    const bool* k = SDL_GetKeyboardState(nullptr);
    if (k[SDL_SCANCODE_RIGHT]) on |= RIGHT;
    if (k[SDL_SCANCODE_LEFT]) on |= LEFT;
    if (k[SDL_SCANCODE_DOWN]) on |= DOWN;
    if (k[SDL_SCANCODE_UP]) on |= UP;
    if (k[SDL_SCANCODE_RETURN]) on |= START;
    if (k[SDL_SCANCODE_Z]) on |= A;
    if (k[SDL_SCANCODE_X]) on |= B;
    if (k[SDL_SCANCODE_C]) on |= C;
    if (k[SDL_SCANCODE_A]) on |= X;
    if (k[SDL_SCANCODE_S]) on |= Y;
    if (k[SDL_SCANCODE_D]) on |= Z;
    if (k[SDL_SCANCODE_Q]) on |= L;
    if (k[SDL_SCANCODE_W]) on |= R;
    for (SDL_Gamepad* g : pads) {
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) on |= RIGHT;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_LEFT)) on |= LEFT;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_DOWN)) on |= DOWN;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_UP)) on |= UP;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_START)) on |= START;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_SOUTH)) on |= A;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_EAST)) on |= B;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) on |= C;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_WEST)) on |= X;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_NORTH)) on |= Y;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)) on |= Z;
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16000) on |= L;
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16000) on |= R;
        const int ax = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX), ay = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY);
        if (ax > 16000) on |= RIGHT;
        if (ax < -16000) on |= LEFT;
        if (ay > 16000) on |= DOWN;
        if (ay < -16000) on |= UP;
    }
    return (uint16_t)~on;
}

static SDL_Renderer* create_renderer(SDL_Window* win, const std::string& pref) {
    SDL_Renderer* ren = nullptr;
    size_t pos = 0;
    while (!ren && pos <= pref.size()) {
        size_t c = pref.find(',', pos);
        std::string name = pref.substr(pos, c == std::string::npos ? std::string::npos : c - pos);
        if (!name.empty() && name != "auto") ren = SDL_CreateRenderer(win, name.c_str());
        if (c == std::string::npos) break;
        pos = c + 1;
    }
    if (!ren) ren = SDL_CreateRenderer(win, nullptr);
    if (!ren) ren = SDL_CreateRenderer(win, "software");
    return ren;
}

// --bezel-preview out.bmp [--with-menu] [--no-bezel] [--hp a,b,c] [--time s]: one picture with
// the software renderer, for checking the bezel layout without a display.
static int bezel_preview(int argc, char** argv, const char* out_bmp) {
    Settings st;
    GameTelemetry tel;
    bool with_menu = false;
    float t = 1.0f;
    int ow = 1920, oh = 1080;
    for (int j = 1; j < argc; j++) {
        if (!std::strcmp(argv[j], "--with-menu")) with_menu = true;
        else if (!std::strcmp(argv[j], "--no-bezel")) st.bezel = false;
        else if (!std::strcmp(argv[j], "--scanlines") && j + 1 < argc) st.scanlines = std::atoi(argv[++j]);
        else if (!std::strcmp(argv[j], "--time") && j + 1 < argc) t = (float)std::atof(argv[++j]);
        else if (!std::strcmp(argv[j], "--size") && j + 1 < argc) std::sscanf(argv[++j], "%dx%d", &ow, &oh);
        else if (!std::strcmp(argv[j], "--hp") && j + 1 < argc) {
            tel.valid = true;
            for (int k = 0; k < 3; k++) tel.hp_max[k] = 100;
            std::sscanf(argv[++j], "%d,%d,%d", &tel.hp[0], &tel.hp[1], &tel.hp[2]);
        }
    }
    if (!SDL_Init(SDL_INIT_VIDEO)) { std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError()); return 1; }
    SDL_Window* w = SDL_CreateWindow("FireHearth preview", ow, oh, SDL_WINDOW_HIDDEN);
    SDL_Renderer* r = w ? SDL_CreateRenderer(w, "software") : nullptr;
    if (!r) { std::fprintf(stderr, "preview renderer failed: %s\n", SDL_GetError()); return 1; }
    Frame fr;
    if (!fr.bezel.load(asset_dirs(argv[0]), "rayearth_16x9")) std::fprintf(stderr, "bezel artwork not found\n");
    fr.draw(r, ow, oh, st, tel, t);
    if (with_menu) { MenuUI m; m.tab = 2; m.render(r, ow, oh, st, FH_VERSION); }
    int rc = 1;
    if (SDL_Surface* sf = SDL_RenderReadPixels(r, nullptr)) { rc = SDL_SaveBMP(sf, out_bmp) ? 0 : 1; SDL_DestroySurface(sf); }
    fr.release();
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(w);
    SDL_Quit();
    return rc;
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--version")) { std::printf("FireHearth %s\n", FH_VERSION); return 0; }
        if (!std::strcmp(argv[i], "--list-renderers")) {
            if (!SDL_Init(SDL_INIT_VIDEO)) { std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError()); return 1; }
            std::printf("video driver: %s\nrender drivers:", SDL_GetCurrentVideoDriver());
            for (int k = 0; k < SDL_GetNumRenderDrivers(); k++) std::printf(" %s", SDL_GetRenderDriver(k));
            std::printf("\n");
            return 0;
        }
        if (!std::strcmp(argv[i], "--bezel-preview") && i + 1 < argc) return bezel_preview(argc, argv, argv[i + 1]);
    }

    Settings st;
    st.load("settings.ini");
    std::fprintf(stderr, "%s", kNotice);
    const std::string disc_path = find_disc(st, argc, argv);
    if (disc_path.empty()) {
        std::fprintf(stderr, "FireHearth: disc not found. Pass your Magic Knight Rayearth (USA) .cue as an argument,\n"
                             "put it next to the executable or in disc/, or set disc= in settings.ini.\n");
        return 1;
    }
    disc_t disc;
    bool check_only = false;
    for (int i = 1; i < argc; i++) if (!std::strcmp(argv[i], "--check")) check_only = true;
    if (!open_disc(disc, disc_path, true)) return 1;
    if (check_only) { disc_close(&disc); return 0; }
    st.disc = disc_path;
    bool interpret = false;
    long max_frames = -1;                      // --frames N: quit after N frames (headless tests)
    const char* shot = nullptr;                // --screenshot F: save the last picture as BMP
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--interpret")) interpret = true;
        else if (!std::strcmp(argv[i], "--frames") && i + 1 < argc) max_frames = std::atol(argv[++i]);
        else if (!std::strcmp(argv[i], "--screenshot") && i + 1 < argc) shot = argv[++i];
        else if (!std::strcmp(argv[i], "--bios") && i + 1 < argc) st.bios = argv[++i];
        else if (!std::strcmp(argv[i], "--hle-bios")) st.bios.clear();
    }
    long frame_no = 0;

    char merr[512];
    // The original BIOS keeps its own raw backup RAM, separate from the HLE BIOS's file.
    saturn_t* sat = saturn_create_ex(&disc, st.bios.empty() ? "backup.ram" : "backup-bios.ram",
                                     st.bios.empty() ? nullptr : st.bios.c_str(), merr, sizeof merr);
    if (!sat) { std::fprintf(stderr, "FireHearth: %s\n", merr); disc_close(&disc); return 1; }
    std::fprintf(stderr, "bios: %s\n", st.bios.empty() ? "built-in HLE" : st.bios.c_str());
    if (interpret) std::fprintf(stderr, "cpu: SH-2 interpreter (--interpret)\n");
    else if (native_attach(sat, NATIVE_ON, merr, sizeof merr)) std::fprintf(stderr, "cpu: SH-2 interpreter: %s\n", merr);
    else std::fprintf(stderr, "cpu: native code (%d recompiled blocks)\n", fh_native_block_count);

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) { std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError()); return 1; }
    const int init_h = 240 * st.window_scale;
    const int init_w = st.bezel ? init_h * 16 / 9 : init_h * 4 / 3;
    SDL_Window* win = SDL_CreateWindow("Magic Knight Rayearth - FireHearth " FH_VERSION, init_w, init_h,
                                       SDL_WINDOW_RESIZABLE | (st.fullscreen ? RG_WINDOW_FULLSCREEN : 0));
    if (!win) { std::fprintf(stderr, "window: %s\n", SDL_GetError()); return 1; }
    SDL_Renderer* ren = create_renderer(win, st.renderer);
    if (!ren) { std::fprintf(stderr, "renderer: %s\n", SDL_GetError()); return 1; }
    std::fprintf(stderr, "renderer: %s\n", SDL_GetRendererName(ren));
    SDL_SetRenderVSync(ren, 1);

    Frame fr;
    if (!fr.bezel.load(asset_dirs(argv[0]), "rayearth_16x9"))
        std::fprintf(stderr, "bezel artwork not found (assets/bezel/rayearth_16x9.ini): running without bezel\n");

    // Sound: the SCSP mix at 44.1 kHz, scaled by volume and boost, then a soft limiter.
    auto audio = max_frames < 0 ? rg_audio_open(44100) : nullptr;
    if (max_frames < 0 && !audio) std::fprintf(stderr, "audio: %s (running silent)\n", SDL_GetError());
    std::vector<int16_t> pcm(8192 * 2);
    auto push_audio = [&]() {
        const int n = scsp_take_samples(sat, pcm.data(), (int)pcm.size() / 2);
        if (!audio || n <= 0) return;
        const float gain = (float)st.volume / 100.0f * std::pow(10.0f, (float)st.boost_db / 20.0f);
        for (int i = 0; i < n * 2; i++) {
            const float x = (float)pcm[i] / 32768.0f * gain;
            const float m = std::fabs(x);                                  // linear to 0.5, then tanh knee to 1.0
            const float y = m < 0.5f ? m : 0.5f + 0.5f * std::tanh((m - 0.5f) * 2.0f);
            pcm[i] = (int16_t)std::lrint((x < 0 ? -y : y) * 32767.0f);
        }
        if (SDL_GetAudioStreamQueued(audio) > 44100 * 4 / 5) return;     // over ~200 ms behind: drop to keep latency
        SDL_PutAudioStreamData(audio, pcm.data(), n * 4);
    };

    GameTelemetry tel;                         // filled by the machine once the party RAM is mapped
    MenuUI menu_ui;
    bool menu = false, running = true;
    std::vector<SDL_Gamepad*> pads;
    const Uint64 t_start = SDL_GetTicksNS();
    Uint64 fps_t0 = t_start;
    int fps_frames = 0;
    double fps = 0;

    auto apply = [&](const MenuAction& a) {
        if (a.toggle_fullscreen) SDL_SetWindowFullscreen(win, st.fullscreen);
        if (a.close_menu) menu = false;
        if (a.quit_app) running = false;
    };

    bool menu_was = false;
    while (running) {
        if (audio && menu != menu_was) { rg_audio_pause(audio, menu); menu_was = menu; }
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            else if (e.type == SDL_EVENT_GAMEPAD_ADDED) {
                if (SDL_Gamepad* g = SDL_OpenGamepad(RG_EV_PAD_WHICH(e))) pads.push_back(g);
            } else if (e.type == SDL_EVENT_GAMEPAD_REMOVED) {
                for (size_t i = 0; i < pads.size(); i++)
                    if (SDL_GetGamepadID(pads[i]) == RG_EV_PAD_WHICH(e)) { SDL_CloseGamepad(pads[i]); pads.erase(pads.begin() + (long)i); break; }
            } else if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
                const int b = RG_EV_BTN(e);
                SDL_Gamepad* g = nullptr;
                for (SDL_Gamepad* p : pads) if (SDL_GetGamepadID(p) == RG_EV_BTN_WHICH(e)) g = p;
                const bool combo = g && SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_START) && SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_BACK);
                if (b == SDL_GAMEPAD_BUTTON_GUIDE || combo) { menu = !menu; if (menu) menu_ui.open(); }
                else if (menu) {
                    if (b == SDL_GAMEPAD_BUTTON_DPAD_UP) apply(menu_ui.handle_key(SDLK_UP, st));
                    else if (b == SDL_GAMEPAD_BUTTON_DPAD_DOWN) apply(menu_ui.handle_key(SDLK_DOWN, st));
                    else if (b == SDL_GAMEPAD_BUTTON_DPAD_LEFT) apply(menu_ui.handle_key(SDLK_LEFT, st));
                    else if (b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT) apply(menu_ui.handle_key(SDLK_RIGHT, st));
                    else if (b == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) menu_ui.prev_tab();
                    else if (b == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) menu_ui.next_tab();
                    else if (b == SDL_GAMEPAD_BUTTON_SOUTH) apply(menu_ui.handle_key(SDLK_RETURN, st));
                    else if (b == SDL_GAMEPAD_BUTTON_EAST) menu = false;
                }
            } else if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                const SDL_Keycode k = RG_EV_KEY(e);
                if (k == SDLK_ESCAPE || k == SDLK_TAB) { menu = !menu; if (menu) menu_ui.open(); }
                else if (k == SDLK_F11) { st.fullscreen = !st.fullscreen; SDL_SetWindowFullscreen(win, st.fullscreen); }
                else if (menu) apply(menu_ui.handle_key(k, st));
            }
        }

        if (!menu) {
            saturn_set_pad(sat, 0, read_pad(pads));
            saturn_run_frame(sat);
            push_audio();
            fr.set_picture(sat->vdp2.frame, sat->vdp2.frame_w, sat->vdp2.frame_h);
            if (sat->quit) running = false;
        }

        int ow = 0, oh = 0;
        SDL_GetCurrentRenderOutputSize(ren, &ow, &oh);
        const float t = (float)((double)(SDL_GetTicksNS() - t_start) / 1e9);
        fr.draw(ren, ow, oh, st, tel, t);
        if (menu) menu_ui.render(ren, ow, oh, st, FH_VERSION);
        if (st.show_fps) {
            SDL_SetRenderDrawColor(ren, 255, 255, 0, 255);
            SDL_RenderDebugTextFormat(ren, 8, 8, "%.1f fps  %s", fps, SDL_GetRendererName(ren));
        }
        if (max_frames >= 0 && ++frame_no >= max_frames) {
            if (shot) {
                if (SDL_Surface* sf = SDL_RenderReadPixels(ren, nullptr)) { SDL_SaveBMP(sf, shot); SDL_DestroySurface(sf); }
            }
            running = false;
        }
        SDL_RenderPresent(ren);

        fps_frames++;
        const Uint64 now = SDL_GetTicksNS();
        if (now - fps_t0 >= 1000000000ull) { fps = fps_frames * 1e9 / (double)(now - fps_t0); fps_frames = 0; fps_t0 = now; }
    }
    if (max_frames < 0) st.save("settings.ini");      // headless test runs leave the settings alone
    if (audio) SDL_DestroyAudioStream(audio);
    for (SDL_Gamepad* g : pads) SDL_CloseGamepad(g);
    fr.release();
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    native_detach(sat);
    saturn_destroy(sat);
    disc_close(&disc);
    return 0;
}
