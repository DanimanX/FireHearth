# Master Plan — FireHearth (Magic Knight Rayearth, Sega Saturn)

Decompilation plan for the boot executable of **Magic Knight Rayearth**
(Sega Saturn, dual Hitachi SH-2), following the same model as
[Taitof3Decomp](https://github.com/DanimanX/Taitof3Decomp): static analysis
in Ghidra 12.1.4 plus differential verification against the original
binary, with a dynamic oracle where it helps.

> References: [`docs/SATURN_HW_MAP.md`](docs/SATURN_HW_MAP.md) ·
> [`docs/SUBSYSTEMS.md`](docs/SUBSYSTEMS.md) ·
> [`docs/DISC_FORMAT.md`](docs/DISC_FORMAT.md) ·
> [`docs/VERSIONS.md`](docs/VERSIONS.md) ·
> [`docs/TOOLCHAIN.md`](docs/TOOLCHAIN.md) ·
> [`baserom/README.md`](baserom/README.md)

---

## 0. Verified environment inventory (2026-12-08)

| Component | State | Evidence |
|---|---|---|
| Ghidra 12.1.4 PUBLIC | Available, tested | `/home/danimanx/opt/ghidra_12.1.4_PUBLIC`; language **`SuperH:BE:32:SH-2`** (import verified on a synthetic binary and on the real dump) |
| JDK 21 | Available | `/home/danimanx/opt/jdk-21` (Temurin 21.0.13.1) |
| Python | Available | 3.13.5 + `capstone` 5.0.7 (`CS_ARCH_SH` / `CS_MODE_SH2` verified) |
| MAME / RetroArch | **Both verified** | MAME 0.289 (`saturn` + `mpr-17933.bin` + `cdb106.bin`) runs headless at ~1160% speed with `tools/mame_trace.lua`; RetroArch + `yabause_libretro.so` (`tools/saturn_oracle.py`) boots USA disc 900 frames (`boot_in_ram: True`, 4.56 MB state dump). |
| PyGhidra | Available | project venv at `tools/.venv` (pyghidra 3.2.0, capstone 5.0.9, py7zr) |
| Game dumps (USA, Japan, Undub) | **Present and verified** | `baserom/*.7z` → extracted to `baserom/<version>/`; all three hash-check (Gate 1) |
| SH-2 toolchain | **Available** | modern `sh-elf-gcc 13.3.0` + binutils 2.44 via `tools/sh-elf/setup.sh` (portable: unpacks the pinned Debian packages with `ar`+`tar` on hosts without dpkg) |
| Wine | **Available, 32-bit PE runs** | `wine 11.23` (Arch, WoW64-only: no `wine32`, no i386 multiarch) — probed, not guessed, by `tools/shc/setup.sh --check` |
| Original Sega compilers | **Both available** | Cygnus `2.7-96q3` (`tools/cc1/`) **and** Hitachi SHC `5.0r32` (`tools/shc/`, run via `tools/shc/cc.py`) — §6 decision now settled: **SHC** |
| `objdiff` / `asm-differ` | Not installed | `make verify` uses its own comparator and says so |

**Gate 0:** `make test` green with no game data. ✅ (69 tests, 2026-12-11; includes SHC compile through wine, SHC continuation-line translation, relocation-aware TU pool-literal verifier tests, `TestTraceMame`, `TestSaturnOracle`, `TestBootableRelocationAndDiscPatch`, and `TestGoldenVectors` for pure `MATCHING` functions)
and `make test-ghidra` (SH-2 import + Saturn map + symbol export). ✅

---

## 1. Acquisition and extraction (`baserom/`)

1. The user places their own dump in `baserom/` (`.cue`+`.bin`, `.iso`, or a
   `.chd` converted to bin/cue). *Nothing is downloaded or distributed by
   this project.*
2. `make extract DISC=baserom/<game>.cue VERSION=usa|japan|undub` →
   `tools/extract_disc.py`:
   - resolves sector geometry from the `.cue` (`MODE1/2048`, `MODE1/2352`,
     `MODE2/2352`) or by sniffing and validating the `CD001` PVD;
   - reads `IP.BIN` from the **system area** (sectors 0..15), not from
     ISO9660;
   - identifies the version from area codes / product number and picks the
     boot executable (first file in the root; on these discs it is `0`);
   - writes `baserom/<version>/{IP.BIN,1ST_READ.BIN,extract.json}`;
   - checks the executable's SHA-256 against `config/versions.json` and
     **fails** on a mismatch.
3. `make check VERSION=<v>` validates size, hash, version, where the magic
   sits inside the executable, and basic SH-2 statistics.

**Gate 1:** ✅ (2026-12-08) All three dumps extract, identify and hash-check:

| Version | Product | Executable | State |
|---|---|---|---|
| `usa` | `T-12706H` | `a3965f13…` | MATCH |
| `japan` | `GS-9018` | `f470ea85…` | MATCH |
| `undub` | `T-12706H` (region-free) | `a3965f13…` | MATCH — identical to `usa` |

Details and evidence in [`docs/VERSIONS.md`](docs/VERSIONS.md).

---

## 2. Static bootstrap in Ghidra

1. `make ghidra` → `tools/ghidra/bootstrap.sh`:
   - imports `baserom/<version>/1ST_READ.BIN` with
     `-loader-baseAddr 0x06004000` and `-processor SuperH:BE:32:SH-2`;
   - `setup_saturn.py` creates the Saturn memory blocks from
     `config/saturn_map.json` (BIOS, Work RAM, CD Block, SCSP, VDP1/VDP2,
     SCU), labels the register bases and creates functions from
     `config/symbols.txt`;
   - runs auto-analysis; `export_symbols.py` dumps the function list to
     `config/symbols.txt` (`0xADDR f name size`).
2. Manual review of this phase:
   - confirm the real entry (`0x06004000` directly, or a `0x1000`-byte
     header with code at `0x06005000`? `make check` reports both cases);
   - resolve jump tables and indirect calls (`jmp @rN`, `jsr @rN`,
     `mov.l @(disp,pc),rN` + `jmp @rN`) using Ghidra references;
   - annotate VBR / vector table if the game installs its own.

Result on the USA dump: **1 285 functions, 200 766 code bytes**, entry at
`0x06004000`.

**Known limitation (observed, not assumed):** static analysis only finds
functions reachable from the entry through `jsr`/`bsr` or through pointers
in literal pools. Routines invoked by pointer — state tables, callbacks,
handlers installed in `VBR` — are not discovered. They must be seeded
explicitly:

- by adding them to `config/symbols.txt` (`0xADDR f name`), which
  `setup_saturn.py` re-imports on the next bootstrap; or
- by capturing executed PCs in an emulator (Phase 5) and generating the
  entry list, the way `seed_trace.py` does in `Taitof3Decomp`.

Until dynamic seeding exists, Ghidra coverage is a lower bound on the real
code.

**Gate 2:** ≥ 95 % of `.text` bytes fall inside Ghidra functions; no
obvious orphan flow at the entry. ⬜ *(Audited 2026-12-10 via `make audit-gate2`
on the 835 584-byte USA `1ST_READ.BIN`: main code `0x06004000..0x060567D6` has
856 functions / 137 842 B across a 337 878 B span; `0x06056800..0x060A9B00` is
340 628 B of read-only data tables; tail/library code `0x060A9B10..0x060BFBAA`
has 427 functions / 62 758 B across a 90 266 B span; 47 648 B are literal
pools/padding and 180 428 B contain 947 candidate SH-2 `sts.l pr,@-r15`
prologues in pointer-invoked tables (**659 pointer-referenced prologues**
statically extracted to `config/unseeded_candidates.txt` via
`tools/trace_mame.py scan-ptrs`). Dynamic PC-trace seeding via
`tools/mame_trace.lua` + `tools/trace_mame.py seed` is ready once a user-supplied
Saturn BIOS is installed for MAME.)*

---

## 3. Baseline extraction (`asm/`)

1. `make split` → `tools/split_binary.py` disassembles every function in
   `config/symbols.txt` with capstone (`SH2 | BIG_ENDIAN`) into
   `asm/<addr>_<name>.s`, with:
   - `.section` / `.global` / `.type` / `.size` directives;
   - `.byte` for undecodable bytes (literal pools, embedded data) instead
     of inventing instructions;
   - a `/* ROM 0xADDR */` comment at each routine's entry.
2. Routines that are not yet matching are studied from there; the listings
   are git-ignored because they derive from the game binary.

**Gate 3:** `asm/` covers 100 % of exported symbols and contains no
undecodable bytes inside `.text`. ✅ (1 285 listings generated)

Extra tooling built for Phase 4:

| Tool | Purpose |
|---|---|
| `make inspect ADDR=0x…` | one function's disassembly, with every PC-relative literal resolved to its value and a memory-region hint |
| `work/decomp/` | Ghidra pseudocode for all 1 285 functions, regenerated by `tools/ghidra/export_decomp.py` |
| `tools/verify_func.py` | compiles a function for SH-2, extracts its bytes and diffs them against the original; emits `work/verify.json` |
| `tools/sh-elf/setup.sh` | fetches a local `sh-elf-gcc 13` (no root) |

---

## 4. Iterative decompilation (`src/`)

Cycle per function, smallest first (leaves before callers):

1. Read the reference `.s` (`make inspect ADDR=0x…` resolves literals) and
   Ghidra's pseudocode (`work/decomp/`).
2. Write C in `src/<subsystem>/<name>.c` with the signature inferred from
   the SH-2 ABI (`r4`–`r7` args, `r0` return, `r8`–`r13` callee-saved).
3. Compile for SH-2 and compare with the original via
   `make verify` / `tools/verify_func.py`:
   - **delay slots**: the instruction after `bra/bsr/bt.s/bf.s/jmp/jsr/rts`
     belongs to the function; the compiler must emit it too;
   - **literal pools**: `.align 4`, `mov.l @(disp,pc)` offsets and constant
     order must agree;
   - **SHC**: shares pools across adjacent functions of the same TU and
     allocates `r0`–`r3` sequentially under `-O0`; keep function order.
4. Mark the result in the source:
   ```c
   // @func 0x06004000 MATCHING
   ```
   or `DECOMPILED` (real C, different codegen) / `NON_MATCHING` (stub or
   known-wrong body, does not count as progress).

**Progress (2026-12-10):** **1 280 / 1 285** functions written as C
(`200 702 / 200 766` code bytes, **100.0 %**), **102 functions verified
byte-exact (`2 416` bytes, 1.2 %)**, **0 compile errors** under both
`sh-elf-gcc 13` (`make verify`) and Hitachi `SHC 5.0r32` (`make verify SHC=1`),
and **120 grouped TUs** under `src/core/tu/` (including the 100% byte-exact
multi-function TUs `tu_060b21e0.c` and `tu_0602c6f4.c`, 6/7 `MATCHING` in
`tu_0600d01c.c`, 5/7 `MATCHING` in `tu_060060e0.c`, and 96-byte `FUN_06005dc0`
in `tu_06005dc0.c`). The remaining 5 `NON_MATCHING` entries (64 bytes) are
documented mid-function symbol mis-splits.

**Gate 4:** ✅ All 1 285 symbols covered with **0 ERROR** under both
`sh-elf-gcc` and Hitachi `SHC 5.0r32` (`tools/verify_func.py` validates
multi-function TUs and every PC-relative literal-pool reference).

---

## 5. Verification and dynamic oracle

- **Static (standard):** `tools/verify_func.py` compiles each function for
  SH-2 and compares bytes with the original, scoring with a longest common
  subsequence so that register numbering and instruction reordering do not
  count as differences. Only byte identity yields `MATCHING`.
- **Dynamic (verified 2026-12-10):** `tools/saturn_oracle.py` (`make oracle-check`)
  boots the USA disc headlessly via RetroArch + `yabause_libretro.so` with the
  user's Saturn BIOS (`mpr-17933.bin`), confirmed loading `1ST_READ.BIN` into
  High Work RAM (`boot_in_ram: True` at 900 frames, 4.56 MB uncompressed state
  snapshot with `MSH2`/`SSH2`/`VDP1`/`VDP2`/`SCU`/`SCSP` chunks). MAME 0.289
  (`tools/mame_trace.lua` + `mpr-17933.bin` + `cdb106.bin`) also runs headless
  at ~1160% speed and captures live SH-2 PCs for `tools/trace_mame.py seed`.
  `tools/test_rebuilt_boot.py` (`make boot-test`) splices an executable into a
  temporary 2 MB Track 1 prefix without modifying `baserom/`: retail
  `1ST_READ.BIN` boots cleanly (`boot_in_ram: True`), and `build/1ST_READ.BIN`
  combined with retail `.rodata` (`--rodata-from baserom/usa/1ST_READ.BIN`,
  preserving `0x06056800..0x060A9B00` including the BSS pointers at
  `0x060A7174`/`0x060A7178`) has been confirmed to boot 900 frames headless in
  Yabause (`boot_in_ram: True`).
- Record the *golden vectors* that are used (input/output of pure
  functions) under `tests/` to prevent regressions. *(Implemented 2026-12-10:
  `TestGoldenVectors` in `tests/run_tests.py` compiles and verifies pure
  `MATCHING` functions natively with zero game data required.)*

**Measured verdict distribution over all 1 285 functions (Hitachi SHC 5.0r32, 2026-12-11):**
130 `MATCHING` (byte-identical, 3 296 B) · 117 `CLOSE` (same operations, different
register numbering) · 900 `PARTIAL` · 135 `DIFFERS` (needs review) ·
3 `STUB`. **Zero `ERROR`** (also **0 `ERROR`** across all 1 285 functions under
`sh-elf-gcc 13`).

**Gate 5:** reproducible build (same hash with the same toolchain) and
verified coverage reported in the README. ✅ (2026-12-10) `make clean && make build`
links all 1 285 functions + `src/boot/sh2_ctrl.s` cleanly into
`build/1ST_READ.elf` and `build/1ST_READ.BIN` (`__start` at `0x06004000`, 0
linker warnings, identical SHA-256 across consecutive clean builds), and the
README coverage block is generated directly from `work/verify_shc.json`.

---

## 6. Open decisions

1. ~~**Matching toolchain**~~ — **settled 2026-12-08: Hitachi SHC 5.0r32.**
   Measured on the whole tree (`make verify SHC=1`): 24 byte-identical
   functions versus 9 for Cygnus `2.7-96q3` *and* 9 for `sh-elf-gcc 13`;
   16 of the 24 are reproduced by no GNU compiler at all. Code shape agrees:
   `rts` delay slots 73% (retail 81%, GNU 51%), literal loads into `r3` 28%
   (retail 36%, GNU ~10%, where `r1` dominates). Details in
   `docs/TOOLCHAIN.md#which-compiler-built-this-game`.
   Still open within (b): **which SHC release**, 5.0r32 or a 5.1x —
   `tools/version_signatures.py` finds no compiler marker in the image, so
   this needs a positive hash match on a linked SGL object, not a guess.
2. ~~**Translation-unit grouping**~~ — **tooled and audited 2026-12-08**:
   `tools/find_tu_bounds.py` recovers the boundaries from the literal pools and
   writes `config/splits.txt` (480 units over the image). The rule is
   validated against the image rather than assumed: all 8 765 literal loads
   made by reachable instructions land inside the unit it assigns. Reaching
   100% took three fixes to the control-flow walk — a delay slot must end its
   path, plain `bt`/`bf` have no delay slot, and `bra` targets must be
   followed — plus a filter that refuses to cut where a pool sits inside a
   function. Audit and attribution in
   `docs/TOOLCHAIN.md#recovering-the-translation-units`.
   Grouping demonstrated on the 24 fully-decompiled multi-function units:
   per-position displacement agreement with retail rises from 6/88 (one file
   per function) to 14/87, and on the best-covered units the displacement
   becomes retail's exact value (`0x060B21E0`: `@(0x4,pc)` -> `@(0x18,pc)`).
   First 100% byte-exact multi-function TUs achieved (`src/core/tu/tu_060b21e0.c`
   and `src/core/tu/tu_0602c6f4.c`), with 244 multi-function TUs now grouped
   under `src/core/tu/` (all clean game-code `< 0x06056800` multi-function TUs
   in `config/splits.txt` are now grouped). Remaining work is body accuracy on the remaining units,
   not layout.
3. ~~**`elfcnv.exe` coverage**~~ — **solved 2026-12-08.** `LNK.EXE` was tried
   and does not help (needs `EXIT` on stdin, produces a SYSROF module that
   `elfcnv`/`rof2bin` reject, and fails on not-yet-decompiled symbols). What
   works is not linking at all: SHC emits assembly (`-code=asmcode`),
   `tools/shc/shc_asm.py` translates it to GNU syntax, `sh-elf-as` assembles
   it. Verified equivalent to the `elfcnv` route on all 226 shared objects
   (185 identical, 44 differing only by GNU as's trailing `nop`), and it
   covers 405 of 406 files. The one exception uses GCC inline assembly, which
   SHC has no syntax for.
4. **Target region/version** — settled 2026-12-08: decompile **`usa`**,
   which is the same executable as the undub (JP voices, EN text). `japan`
   stays as a separate target, only if localization is being compared; it
   would need its own `config/symbols.txt`.
5. **Scope**: currently `1ST_READ.BIN` (`835 584` B, boot executable `0`).
   Audited 2026-12-10 on the USA ISO9660 filesystem (`docs/SUBSYSTEMS.md` §5):
   the disc also carries 16 stage overlays (`OL00.BIN`–`OL15.BIN`, `98 304` B =
   `0x18000` B each) plus `SDDRVS.BIN` (`20 482` B, SCSP 68000 sound driver),
   which would require capturing their runtime load addresses in Phase 5 if
   brought into scope later.
6. **End-to-end bootable milestone (2026-12-11):** `build/1ST_READ_BOOTABLE.BIN`
   now boots cleanly end-to-end on Sega Saturn (verified via `make patch-disc`
   + `tools/saturn_oracle.py` past 1800+ frames, `in_ram=True`, zero BIOS
   reboots or exceptions). Key enablers:
   - Replaced 449 hardcoded retail function-pointer casts across 103 files in
     `src/core/` with ELF-verified linked C symbols, plus wired all IRQ/VBR
     handlers (V-Blank IN/OUT, SMPC INTBACK, SCSP, SCU DMA ch0-2, Slave SH-2,
     and VBR exception vectors).
   - Implemented unlisted GFS CD-transfer (`0x060BB5CA..0x060BB7E2`), GFCD/GFTR
     (`0x060BBEF0..0x060BC018`, `0x060BAEB0..0x060BB0F4`), and Cinepak GFS
     stream (`0x060B3B86..0x060B3E0C`, `0x060B9760`) vtable helpers, and fixed
     runtime bugs in `CDC_CmdExec` (`FUN_060b78de`), `GFS_CdInit` (`FUN_060bc0fc`),
     `GFS_GetRootDirInfo` (`FUN_060b5770`), `GFCD` task/command wrappers
     (`FUN_060bd1b0`, `FUN_060be100`, `FUN_060be1c0`, `FUN_060be280`,
     `FUN_060bdf14`, `FUN_060be05c`), `GFTR` dispatchers (`FUN_060baa6a..baacc`,
     `FUN_060bae68`), `FUN_0602bc70` (`SDDRVS.BIN` load + `SND_Init`),
     `FUN_060b3904` (SCU DMA copy), and `FUN_0602c84c` (`SndSeqStat` stack
     buffer size).
   - Added `tools/relocate_bootable.py` (splices retail `.rodata` + `.data` and
     relocates 26 big-endian function pointers to `build/1ST_READ.elf`),
     `tools/patch_disc.py`, and `Makefile` targets `make patch-disc` and
     `make run-ymir`.
   - Verified boot progression: `_start` -> `sys_init_hardware` (`0x1028E`) ->
     `GFS_Init` (returns `115` root ISO9660 entries) -> `SDDRVS.BIN` + `SND_Init`
     -> `smpc_bup_init` -> `FUN_06004f08` (`0x102CB`) -> `mkr_main` loop ->
     opening FMV -> live Title Screen (`FUN_060355a8`, sustained past 1800+ frames).
7. **Full Cinepak FMV, portability cleanup, and relocation-aware verifier (2026-12-11):**
   - Made `tools/verify_func.py` relocation-aware for `R_SH_DIR32` `.text` symbol
     relocations in literal pools, recovering SHC 5.0r32 verification to
     **128 MATCHING** (`10.0%` byte-identical) and **138 DIFFERS** with **0 errors**
     in both `make verify` and `make verify SHC=1`. Added SHC `+` continuation-line
     joining in `tools/shc/shc_asm.py`.
   - Fixed all 13 remaining literal-pool deref bugs across `src/core/` (including
     embedding the 92-word retail `MTH_Atan` table in `FUN_060b1e28.c` and fixing
     SH7604 FRT timer reads `0xFFFFFE12/13` in `FUN_060b998c`), resolved remaining
     hardcoded call sites (`SND_PauseSeq`/`SND_ContSeq` in `tu_060b2ddc.c`,
     `tu_060b43d8.c`, `tu_0601d930.c`, `tu_0601deec.c`), and replaced 419
     function-pointer casts across 94 files with typed `extern` prototypes
     (**0** GCC `-Wall` `non-compatible type` warnings).
   - Implemented all 4 16-bpp Cinepak decoder callbacks (`0x060BE7EC`, `0x060BEC14`,
     `0x060567D8`, `0x060568F8`) in `src/core/tu/tu_060be504.c`, the full
     `CPK_Task` (`0x060B9760`) in `src/core/tu/tu_060b9360.c`, and fixed the
     last-sector byte-count subtraction (`o16`/`o20` swap) in `FUN_060bbef0`
     (`src/core/tu/tu_060bbbc0.c`). Verified full FMV decoding + playback stability
     through **3000+ frames** (`in_ram=True`, zero exceptions or BIOS reboots).
8. **FMV picture/audio and controller input fixed against retail (2026-12-12):**
   - 16-bpp Cinepak block decoders now index the centred codebook pointer
     tables (`FUN_060b8586`, `ptr = table + 128`) with signed bytes, as the
     retail `mov.b` does; unsigned indices >= 128 produced blocky black FMV.
     `FUN_060be562` (24-bpp codebook decoder) rewritten from the retail
     listing (full/selective chunks, `T[y+2u]<<16 | T[y-((u+2v)>>1)]<<8 | T[y+2v]`).
   - `FUN_060b99d4`/`FUN_060b9a18` keep the FRT timestamp at `+0x94`, not
     `+0x90`, which is the sample base `FUN_060bf980` uses for the SCSP PCM
     ring's free space; the clobber caused a stutter every 0.25 s CPK audio chunk.
   - The SMPC INTBACK handler (unlisted, `0x060AA0F2..0x060AA6CC`) is now
     implemented in full instead of a stub that only wrote IREG0, so pad
     data reaches the PER buffer (`0x060A13D8`) and the game responds to input.
   - Added `tools/libretro_run.py`: headless Yabause libretro runner with
     scripted joypad presses, PPM screenshots and high-work-RAM dumps. With
     it, the rebuilt disc matches retail through intro FMV, title, menu and
     New Game (pixels, audio blocks, pad words `0x060A13DA`/`0x060A13E6`).
9. **Native PC recompilation started in `recomp/` (2026-12-12):** same repository
   as the decompilation. Engines: decompiled C + static SH-2 → C recompiler with
   an own SH-2 interpreter as fallback/`--verify`; new VDP1/VDP2 GPU renderer
   (SDL_GPU) with a software reference; Musashi 68000 + SCSP for sound; CD block
   HLE over the user's disc image; no BIOS. Phase 1 (host, disc reader, menu,
   illustrated 16:9 bezel) done. Plan: [`recomp/docs/PLAN.md`](recomp/docs/PLAN.md).

---

## 7. Repository conventions

- `baserom/`, `build/`, `ghidra_proj/` and `work/` are git-ignored
  (`ghidra_proj/` holds game bytes).
- **All repository content is written in English**: documentation, code
  comments, commit messages, tool output and file names.
- One `src/` file per function or small TU; the file name matches the
  symbol.
- Never edit `baserom/`; every transformation writes to `build/` or `asm/`.
- Every new function carries its `@func` marker so `make coverage` can
  measure it.
