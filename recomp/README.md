# FireHearth recomp — Magic Knight Rayearth (Sega Saturn) for PC

Native PC recompilation of **Magic Knight Rayearth** (Sega Saturn, USA), built
on the FireHearth decompilation in this repository. Architecture and phases:
[`docs/PLAN.md`](docs/PLAN.md).

> **Bring your own disc.** Nothing from the game is included. You need your own
> original disc dumped to `.cue/.bin` (or `.iso`). Only the USA release
> (T-12706H, boot program crc32 `7fb0c226`) is supported.

## State

Phase 1 (host) is done: window, settings, in-game menu, illustrated 16:9 bezel
with animated gems, magic circles and particles, disc identification. The
Saturn machine (phase 2+) is not connected yet, so the game area shows a test card.

## Building

```bash
cmake -S recomp -B recomp/build -G Ninja
cmake --build recomp/build
ctest --test-dir recomp/build
```

SDL3 is used from the system or downloaded. Handheld build: `-DFH_SDL2=ON`.

## Running

```bash
recomp/build/firehearth "/path/to/Magic Knight Rayearth (USA).cue"
recomp/build/firehearth --check disc.cue          # identify the disc and exit
recomp/build/firehearth --bezel-preview out.bmp   # render one bezel picture (no display needed)
```

The disc can also go next to the executable, in `disc/`, or in `settings.ini` (`disc=`).

| Key / button | Action |
|---|---|
| Esc / Tab, Select+Start, Guide | In-game menu |
| Q/E, L1/R1 | Menu tabs |
| F11 | Fullscreen |

## Bezel

`assets/bezel/rayearth_16x9.jpg` + `rayearth_16x9.ini`. The `.ini` holds the
screen opening and the positions of the animated elements in image pixels, so a
new picture only needs the file updated.
