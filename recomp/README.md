# FireHearth recomp — Magic Knight Rayearth (Sega Saturn) for PC

Native PC recompilation of **Magic Knight Rayearth** (Sega Saturn, USA), built
on the FireHearth decompilation in this repository. Architecture and phases:
[`docs/PLAN.md`](docs/PLAN.md).

> **Bring your own disc.** Nothing from the game is included. You need your own
> original disc dumped to `.cue/.bin` (or `.iso`). The USA release (T-12706H,
> boot program crc32 `7fb0c226`), the Undub, and the Brazilian Portuguese
> translation disc (crc32 `9b341884`) are supported.

<p align="center"><img src="../assets/recomp_demo.gif" alt="Recomp running with the bezel and the menu" width="720" /></p>

## State

Phases 1–8 are done, and Phase 9 packaging is built in CI (details in [`docs/PLAN.md`](docs/PLAN.md)):

- host: window, settings, in-game menu, full-screen upscaling by default (4:3, Integer,
  Full Screen, and 16:9 Widescreen selectable in VIDEO), optional illustrated 16:9 bezel
  with animated gems, magic circles and particles, 2-gamepad support, disc identification;
- audio & language defaults: Japanese audio and English text/subtitles by default, all
  selectable in the menu (AUDIO → Audio Language, VIDEO → Subtitles, SYSTEM → Text & Subtitles:
  English, Japanese, or Portuguese), with live Undub/USA audio disc overlay, built-in
  Portuguese (PT-BR) text/font patch (`assets/lang/pt_br.fhp`), and `.srt` / built-in FMV
  subtitle rendering;
- machine: SH-2 interpreter, SCU, SMPC, CD block HLE (with Fast CD Loading toggle),
  VDP1/VDP2 software renderer, SCSP with the game's own sound driver on a 68000 — no BIOS
  needed. The game boots through the intro movie, title and main menu, picture-identical to Yabause;
- native code: the boot program and the 16 stage overlays are recompiled to C at
  build time from your disc, on both SH-2s, with a gradual decompiled-C override bridge
  (`src/machine/decomp_bridge.c`); in gameplay 99.99 % of the game's instructions run native,
  checked block by block against the interpreter (`--verify`, zero divergences over a gameplay stretch);
- sound: SCSP slots, envelopes, FM, effect DSP and CD-DA (with `music/trackNN.flac|ogg|wav`
  replacement support via AUDIO → CD Music), played through SDL; boot, intro movie and title
  correlate 0.99 with Yabause;
- your own Saturn BIOS, when found, boots the game as on the console (Saturn logo,
  the BIOS loads the disc itself); without one, the built-in HLE BIOS does;
- GPU video (SDL_GPU, Vulkan SPIR-V and optional Metal MSL via `spirv-cross`): VDP1 and VDP2
  redrawn at 1×–8× the native 320×224 by compute shaders, bit-identical to the software renderer
  at 1×; optional xBR, HD texture packs (`textures/<hash>.png`, `--dump-textures DIR`), CRT look
  and a smoothed intro movie. Falls back to the software picture without a GPU device
  (`--software-video` forces it);
- Audio Remaster (menu AUDIO → Audio Engine, `audio_remaster=` in `settings.ini`): an
  optional mastering pass on the SCSP mix (DC block, 3-band EQ, exciter, bass-safe
  widening, light plate reverb, compressor) loudness-matched to the Original, which
  stays bit-for-bit the plain mix when the pass is off; switching crossfades in 20 ms;
- Save states (F2/F4, slots F6/F7), rebinding (menu INPUT) and the party on the bezel
  (HP, MP, knight in play, spells).

## Packages

Packaged builds (`-DFH_PACKAGE=ON`) run the game's code on the SH-2 interpreter, because
the native code is generated from the user's disc and cannot be shipped. Pictures and sound
are the same and the speed is the same; see `docs/PLAN.md`, "Whole game". They keep
`settings.ini`, states and `disc/` in the user's data folder, or next to the program when
`portable.txt` is there. When no disc is found they ask for the `.cue`. Scripts are in
`packaging/`, and `.github/workflows/packages.yml` builds them all; a `v*` tag publishes them:

| Package | Script | Notes |
|---|---|---|
| Linux AppImage (x86_64) | `packaging/linux/make_appimage.sh` | built on Ubuntu 22.04, SDL3 static |
| Windows zip (x64) | `packaging/windows/make_zip.sh` | MSYS2 MinGW, or cross with `mingw-w64.cmake`; portable |
| macOS app (universal) | `packaging/macos/make_app.sh` | software picture (SDL_GPU wants Metal shaders there) |
| PortMaster (aarch64) | `packaging/portmaster/make_port.sh` | SDL2, Debian bullseye (glibc 2.31) |

## Building

```bash
cmake -S recomp -B recomp/build -G Ninja -DFH_DISC="/path/to/Magic Knight Rayearth (USA).cue"
cmake --build recomp/build
FH_TEST_DISC="/path/to/Magic Knight Rayearth (USA).cue" ctest --test-dir recomp/build
# optional BIOS tests: also set FH_TEST_BIOS=/path/to/saturn_bios.bin when configuring
```

`FH_DISC` lets the build recompile the game's boot program to C from your disc;
without it everything runs on the SH-2 interpreter. SDL3 is used from the system
or downloaded. The GPU video needs `glslc` (shaderc / the Vulkan SDK) at build time;
without it only the software picture is built. Handheld build: `-DFH_SDL2=ON`.

## Running

```bash
recomp/build/firehearth "/path/to/Magic Knight Rayearth (USA).cue"
recomp/build/firehearth --check disc.cue          # identify the disc and exit
recomp/build/firehearth --bezel-preview out.bmp   # render one bezel picture (no display needed)
recomp/build/firehearth disc.cue --interpret      # force the SH-2 interpreter
recomp/build/fhrun disc.cue --frames 3000 --verify  # headless run, native code checked
recomp/build/firehearth disc.cue --bios saturn_bios.bin  # boot through this BIOS file
recomp/build/firehearth disc.cue --hle-bios               # the built-in HLE BIOS
```

The disc can also go next to the executable, in `disc/`, or in `settings.ini` (`disc=`).
The game boots through your own 512 KB Saturn BIOS dump (USA/Europe) when it finds
one: `bios=` in `settings.ini` or `--bios`; otherwise `saturn_bios.bin`,
`mpr-17933.bin` or `sega1003.bin` in the working folder, `bios/`, `system/` or
RetroArch's system folder. It keeps its own `backup-bios.ram`. Without a BIOS the
built-in HLE BIOS runs the game (`bios=hle` or `--hle-bios` forces it). BIOS files
are not shipped.

Default controls; the menu's INPUT tab rebinds every Saturn button to one key and one
gamepad input (Enter or South on a row, then press the new one; Backspace clears the
key), kept in `settings.ini` as `key_<button>=` / `pad_<button>=`.

| Key / button | Saturn pad / action |
|---|---|
| Arrows, D-pad, left stick | D-pad |
| Enter, Start | Start |
| Z / X / C, South / East / R1 | A / B / C |
| A / S / D, West / North / L1 | X / Y / Z |
| Q / W, L2 / R2 | L / R |
| Esc / Tab, Select+Start, Guide | In-game menu |
| Q/E, L1/R1 | Menu tabs |
| F11 | Fullscreen |
| F2 / F4 | Save / load state (current slot) |
| F6 / F7 | Previous / next state slot (0–9) |

Save states hold the whole machine (both SH-2s, RAM, VDP1/VDP2, SCSP and 68000, CD
block) in `states/rayearth-bios-N.fhs` or `rayearth-hle-N.fhs`. A state only loads into
the same disc and boot mode, from the same build. `--load-state FILE` starts from one.

## Bezel

`assets/bezel/rayearth_16x9.jpg` + `rayearth_16x9.ini`. The `.ini` holds the
screen opening and the positions of the animated elements in image pixels, so a
new picture only needs the file updated.

The gems follow the party, read from work RAM every frame (`src/host/telemetry.h`):
each knight's gem glows with her HP (blinking under 25 %), a ring around it shows her
MP, the knight being played wears a halo, one spark per spell she has learned sits
above her gem (the selected spell larger, spells she lacks the MP for dim), and a spell
(her MP going down by its cost) flares her gem, bigger for costlier spells, and the
magic circles. Before New Game the table is empty and only
the idle animation plays. `--bezel-preview` takes `--hp`, `--mp` (percent),
`--active k`, `--casting k` and `--spells n:s,n:s,n:s` (learned:selected) to show these
without a game. `--events FILE` and `--pad-log FILE` drive the app with scripted keys and
pad buttons for tests (`tests/app_events.txt`); `--screenshot` draws its picture off screen at
1920x1080, whatever size the desktop gave the window. `--record DIR` saves every
shown picture as it appears in the window (bezel, menu and notices) to `DIR/NNNNNN.bmp`, at
`--record-size WxH` (960x540) and every `--record-every N` pictures; `--record-fps N` takes
one picture per 1/N s of wall-clock time instead, and `--events-hz N` times `--events` in 1/N s
rather than in shown pictures, so both follow the game whatever the display's refresh rate.
The README GIFs are made this way by `tools/make_gifs.py DISC OUT` from `tests/gif/*.txt`.
