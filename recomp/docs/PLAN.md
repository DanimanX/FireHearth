# Recompilation plan — FireHearth recomp (Magic Knight Rayearth, Saturn → PC)

Native PC build of Magic Knight Rayearth (USA, T-12706H) that runs the FireHearth
decompilation as native code, in the same spirit as ReplicantGaiden, but with
**new native engines** instead of emulator cores. Decompilation (`../src`) and
recompilation (`recomp/`) live in the same repository.

## Engine decisions (2026-12-12)

| Area | Decision | Why |
|---|---|---|
| Main SH-2 (game code) | **Native C**: the decompiled functions from `../src`, plus a static SH-2 → C recompiler for everything not decompiled yet (overlays `OL00`–`OL15`, slave SH-2 jobs, BIOS-call stubs) | Native speed, debuggable C; full coverage without waiting for the decomp |
| SH-2 safety net | **Own SH-2 interpreter** (MIT), generated from the same instruction-semantics table as the recompiler. Unknown/unverified code falls back to it; a write journal with rollback lets `--verify` run native and interpreted side by side and report the first divergence | Same differential model as ReplicantGaiden, but without GPL code |
| Video | **New VDP1 + VDP2 engine, GPU first** (RT64-style): every frame the VDP1 command list and VDP2 register/VRAM state are turned into GPU draws through SDL_GPU (Vulkan / D3D12 / Metal), GLES2 path for handhelds. A software renderer at native resolution is kept as the reference that is compared pixel by pixel with Yabause | Real 1×–4× re-rasterisation (not upscaling), HD texture replacement, widescreen hacks become possible |
| Sound | **Emulated**: 68000 (Musashi, MIT) running the disc's `SDDRVS.BIN` + a new SCSP implementation (32 slots, FM, DSP, PCM streaming for FMV), CD-DA mixed from the disc or from replacement files | The sound driver is small and must be sample-exact; nothing to gain recompiling it |
| CD | **HLE**: the CD block / GFS calls are served from the user's `.cue/.bin`/`.iso` through `src/disc` (instant loads by default, original timing optional) | No CD-block firmware, no BIOS needed |
| BIOS | **None**: the BIOS services the game calls (SMPC, interrupt vectors, `SYS_*` routines) are reimplemented natively | BYOD only for the disc |
| Licences | Everything in `recomp/` is MIT; no Ymir (GPL-3) or MAME (mixed) code is copied | Same licence as the other recomp projects |

## Target picture

```
disc image (user's own, BYOD) ──> src/disc ──> CD block HLE (GFS/CDC commands)
                                                     │
main SH-2: decompiled C + recompiled overlays ──┬─> work RAM / VDP / SCU / SMPC registers (memory map)
            └─ fallback: SH-2 interpreter       │
slave SH-2: recompiled jobs / interpreter      ─┘
                                                     │
VDP1 command list + VDP2 state ──> GPU renderer (SDL_GPU, N×)  |  software reference (1×)
68000 + SDDRVS.BIN ──> SCSP ──> mixer (+CD-DA) ──> Audio Remaster DSP ──> boost/limiter ──> SDL audio
host: window, input (Saturn pad), menu, settings.ini, 16:9 bezel, headless/CI
```

## Enhancements (same set as the other recomp projects)

- Internal resolution 1×–4× (VDP1 polygons/sprites and VDP2 planes re-rasterised).
- HD textures: live xBR on decoded VDP1 sprites and VDP2 cells (hash cache), plus
  PNG dump/replace packs.
- FMV: Cinepak upscale + deblocking for the movies.
- CRT scanlines, nearest/bilinear, 4:3 / integer / stretch.
- Audio Remaster DSP, +dB boost with soft limiter, CD-DA replacement
  (`music/trackNN.flac|ogg`).
- Fast CD loading, backup RAM saved to file, save states, 2 pads, rebinding.
- **Illustrated 16:9 bezel** (`assets/bezel/rayearth_16x9.jpg`): the layout lives
  in `rayearth_16x9.ini` (screen opening, gem and magic-circle positions, particle
  areas). The gems glow with Hikaru/Umi/Fuu HP and the circles flare on spells
  once the party RAM is mapped (`GameTelemetry`); until then only the idle
  animation plays.
  - The current artwork's opening is 1506×1405 (aspect 1.07), so the 4:3 game has
    bars above and below. A regenerated picture should use an exact 4:3 opening of
    1872×1404 at `408,54,2279,1457`; only the `.ini` changes.
- Headless mode and `--bezel-preview` for CI; `--verify` differential testing.
- Builds: Linux/Windows/macOS (SDL3) and PortMaster (SDL2/GLES2, `-DFH_SDL2=ON`).

## Phases

| # | Phase | Done when |
|---|---|---|
| 1 | Host: CMake, disc reader, settings, menu, bezel, BYOD check | ✅ 2026-12-12: window + bezel + menu; `--check` identifies the USA disc (boot `0`, crc32 `7fb0c226`); ctest green |
| 2 | Machine core: memory map, SH-2 interpreter, SMPC/SCU/interrupts, BIOS HLE, CD HLE; game boots from the disc's `0` under the interpreter | Work RAM after boot matches Yabause (`tools/libretro_run.py --hwram`) |
| 3 | Native code: link `../src` functions through a dispatch table (address → C), journal + rollback, `--verify` | Title screen reached with native code, zero divergences |
| 4 | Software VDP1/VDP2 reference renderer | Attract, title and menu frames identical to Yabause |
| 5 | Sound: Musashi + SCSP + CD-DA + Cinepak PCM | Intro FMV audio correlates with Yabause capture |
| 6 | GPU renderer (SDL_GPU) N×, xBR, CRT, FMV upscale | Matches the reference at 1×; 60 fps at 4× |
| 7 | Static SH-2 → C recompiler for overlays and slave code | `--verify` clean through a full playthrough segment |
| 8 | Bezel telemetry (party HP/MP, spells), Audio Remaster, save states, rebinding | — |
| 9 | Packages: Linux/Windows/macOS + PortMaster | Tested on a handheld |

## Verification

- `ctest` in `recomp/build`: no-disc message, bezel preview, and (with
  `FH_TEST_DISC=/path/disc.cue`) the disc identity check.
- Oracle: Yabause through `tools/libretro_run.py` (frames, audio, work-RAM dumps,
  scripted pad input).
