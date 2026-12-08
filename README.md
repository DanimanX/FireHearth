<div align="center">
  <img src="assets/banner.png" alt="FireHearth — Magic Knight Rayearth Decompilation" width="100%" />

  # FireHearth

  [![Platform](https://img.shields.io/badge/Platform-Sega%20Saturn%20(SH--2)-1E40AF?style=flat-square)](#)
  [![Game](https://img.shields.io/badge/Game-Magic%20Knight%20Rayearth-991B1B?style=flat-square)](#)
  [![Language](https://img.shields.io/badge/Language-C%20%2F%20SH--2%20ASM-B91C1C?style=flat-square)](#)
  [![Target](https://img.shields.io/badge/Target-1ST__READ.BIN%20(0x06004000)-15803D?style=flat-square)](#)

  **Decompiling *Magic Knight Rayearth* (魔法騎士レイアース) for the Sega Saturn.**

  [![X](https://img.shields.io/badge/X-%40DanimanX-000000?style=flat-square&logo=x&logoColor=white)](https://x.com/DanimanX)
  [![Web](https://img.shields.io/badge/Web-danimanx.org-1E40AF?style=flat-square&logo=firefoxbrowser&logoColor=white)](https://danimanx.org)
  [![GitHub](https://img.shields.io/badge/GitHub-DanimanX-181717?style=flat-square&logo=github&logoColor=white)](https://github.com/DanimanX)
</div>

---

Static decompilation and reverse-engineering workspace for **Magic Knight
Rayearth** on the **Sega Saturn** (Hitachi SH-2, big-endian, 1995).

The project follows the same closed-loop methodology as
[Taitof3Decomp](https://github.com/DanimanX/Taitof3Decomp): static analysis
in **Ghidra 12.1.4** (`SuperH:BE:32:SH-2`) feeding an iterative
matching-decompilation loop, with every recovered function compiled back to
SH-2 machine code and diffed against the original `1ST_READ.BIN`.

> **Status: 5.0% decompiled to C.** Ghidra recovers **1 285 functions**
> (`200 766` code bytes) in the USA executable; **389** of them are written as
> C in `src/`, compiled for SH-2 and diffed against the original. **9** are
> byte-identical, which is the only verdict that proves equivalence.
>
> Sega's 1996 compiler **is** available now: `GNU C version cygnus-2.7-96q3
> SOA-960904` is reconstructed and verified upstream, and this repository
> fetches or builds it (`tools/cc1/`). Diffing against it still yields the
> same 9 byte-identical functions, because
> [measured code shape](docs/TOOLCHAIN.md#which-compiler-built-this-game)
> says this title was built with **Hitachi SHC**, not GNU C: the binary
> loads literals into `r3` 36% of the time where both GNU compilers use
> `r1` ~75% of the time, and fills 81% of `rts` delay slots against 51%.
>
> SHC ships as 32-bit Windows PE. On an **x86-64 host** it runs natively
> under wine32 — `tools/shc/setup.sh` then `python3 tools/calibrate.py
> --matrix`. On this ARM host every emulation route was tried and failed;
> the measurements are in
> [`docs/TOOLCHAIN.md`](docs/TOOLCHAIN.md#on-an-aarch64-host-what-this-machine-could-not-do).
>
> No game binary is in the repository: `baserom/` is git-ignored by
> construction. Supply your own dump and see
> [`baserom/README.md`](baserom/README.md).

<!-- coverage:start -->
### Decompilation progress — Magic Knight Rayearth

**5.2% decompiled to C · 9 functions verified byte-exact**

`##......................................`

| | functions | code bytes | % of code in functions |
|---|---:|---:|---:|
| Decompiled to C | 394 / 1285 | 10354 / 200766 | **5.2%** |
| …of which byte-exact (MATCHING) | 9 | 40 | 0.0% |
| **Remaining** | 891 | 190412 | **94.8%** |

NON_MATCHING: 12.

Verifier: 9 byte-identical · 154 need review (DIFFERS) · 0 errors.
<!-- coverage:end -->

---

## Disc versions

Two retail builds plus a fan undub are supported. `VERSION=` selects one.

| `VERSION` | Disc | Executable |
|---|---|---|
| `usa` | Working Designs, 1998 (`T-12706H`) | `a3965f13…` |
| `japan` | Sega, 1995 (`GS-9018`) | `f470ea85…` |
| `undub` | JP voices + English text, region-free | `a3965f13…` — **same as `usa`** |

The undub patches only `IP.BIN` and voice assets (267 `.ADP`, 35 `.CPK`,
14 `.SND`, `CDDA1`): its boot executable is byte-identical to the USA
release. So `usa` is the decompilation target for both, and a `MATCHING`
verification carries over. `japan` is a different build with its own code.

Measured evidence, hashes and how to register a new disc:
[`docs/VERSIONS.md`](docs/VERSIONS.md) and
[`config/versions.json`](config/versions.json).

## Architecture

```
baserom/ (user-owned .cue/.bin/.iso)
   │  tools/extract_disc.py          system area → IP.BIN
   │                                 ISO root    → boot executable
   ▼
baserom/<version>/1ST_READ.BIN (loads at 0x06004000)
   │  tools/ghidra/bootstrap.sh      Ghidra import + Saturn memory map
   ▼
Ghidra project ──► config/symbols.txt ──► tools/split_binary.py ──► asm/
   │                                                                    │
   │  (C draft per function)                                           │
   ▼                                                                    ▼
src/  ──► sh-elf-gcc (target compiler) ──► build/1ST_READ.elf ──► objdiff vs baserom/<version>
   │
   └──► make coverage ──► README progress block
```

## Target hardware

| Component | Detail |
|---|---|
| Main CPUs | 2 × Hitachi **SH7604** (SH-2), 32-bit RISC, big-endian, 16-bit opcodes, delay slots |
| Sound CPU | MC68EC000 + SCSP (512 KB sound RAM) |
| Work RAM | Low 1 MB @ `0x00200000`, High 1 MB @ `0x06000000` |
| CD Block | `0x05800000` |
| VDP1 / VDP2 | `0x05C00000` / `0x05E00000` |
| SCU (+DSP) | `0x05FE0000` |
| Boot image | `IP.BIN` (system area) → boot executable loaded at **`0x06004000`**; on this disc the ISO name is `0` |
| Cache-through | mirror at `addr | 0x20000000`; resolve with `addr & 0x1FFFFFFF` |

Full map, calling convention and boot chain:
[`docs/SATURN_HW_MAP.md`](docs/SATURN_HW_MAP.md).

## Repository layout

```
FireHearth/
├── assets/             # banner.png (AI-generated project art, not game data)
├── baserom/            # user-owned disc image + extracted binaries (git-ignored)
├── asm/                # disassembled SH-2, split by translation unit
│   └── nonmatchings/   # routines not yet byte-exact
├── src/                # decompiled C (mirrors asm/)
├── include/            # saturn_hw.h, sh2.h, game structs
├── tools/              # extractor, splitter, coverage, Ghidra scripts
├── config/             # versions.json, saturn_map.json, symbols.txt, splits.txt, linker.ld
├── docs/               # hardware map, disc format, toolchain notes
├── tests/              # tooling tests (synthetic ISO, no game data required)
├── build/              # objects / ELF / maps (git-ignored)
└── PLAN.md             # phase-by-phase master plan
```

## Quick start

```bash
# 1. Tooling self-test — works with no game data
make test

# 2. Put your own disc image (cue+bin, iso) in baserom/, then pick a build:
make versions                       # usa | japan | undub
make extract DISC=baserom/mkr.cue VERSION=usa
make check   VERSION=usa

# 3. Import into Ghidra and export the function list
make ghidra

# 4. Disassemble the recovered functions
make split

# 5. Decompile in src/, then track progress
make coverage

# Optional: diff with Sega's original 1996 compiler instead of modern gcc
tools/cc1/setup.sh           # or tools/cc1/build_native.sh
make verify CC1=1

# Optional: the SHC route (x86-64 host; on ARM see docs/TOOLCHAIN.md)
tools/shc/setup.sh
python3 tools/calibrate.py --matrix
```

`make help` lists every target.

## Toolchain

Matching output requires the compiler the game was built with (Cygnus
`2.7-96Q3` `sh-elf-gcc` or Hitachi `SHC 5.0/5.1`), which this repository
does **not** ship. See [`docs/TOOLCHAIN.md`](docs/TOOLCHAIN.md) for the
matching rules (delay slots, literal pools, SHC temp-register allocation)
and how to point the build at a locally installed compiler
(`SH_CC=/path/to/sh-elf-gcc`). A modern `sh-elf-gcc` is enough for readable
(non-matching) builds.

## Repository language

Everything in this repository is written in **English**: documentation, code
comments, identifiers, tool output and commit messages. Issue reports and
pull requests in English are welcome; the game's original text assets stay in
whatever language the disc ships.

## Author

**DanimanX** — decompilation, reverse engineering and tooling.

- X: [@DanimanX](https://x.com/DanimanX) — development news and release updates
- Web: [danimanx.org](https://danimanx.org)
- GitHub: [@DanimanX](https://github.com/DanimanX)
- Bugs and technical discussion: [GitHub issues](https://github.com/DanimanX/FireHearth/issues)

Related project: [Taitof3Decomp](https://github.com/DanimanX/Taitof3Decomp), the arcade
(Taito F3) pipeline this workspace follows.

## Legal notice

> [!IMPORTANT]
> This project contains no game code, ROMs, or assets. *Magic Knight
> Rayearth* is © CLAMP / Kodansha / Sega. All target binaries must be
> dumped by the end user from their own legally acquired disc, exclusively
> for preservation, study and research. Do not commit disc images or
> extracted binaries: `baserom/` is git-ignored by construction.
>
> `assets/banner.png` is an AI-generated illustration made for this
> repository; it is not extracted from the game and contains no game data.
>
> The "undub" build is a fan-made patch of the retail USA disc. It is not
> created, hosted or distributed by this project; `config/versions.json`
> only records its executable hash so the tooling can recognise it.
