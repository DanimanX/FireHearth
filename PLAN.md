# Master Plan — FireHearth (Magic Knight Rayearth, Sega Saturn)

Decompilation plan for the boot executable of **Magic Knight Rayearth**
(Sega Saturn, dual Hitachi SH-2), following the same model as
[Taitof3Decomp](https://github.com/DanimanX/Taitof3Decomp): static analysis
in Ghidra 12.1.4 plus differential verification against the original
binary, with a dynamic oracle where it helps.

> References: [`docs/SATURN_HW_MAP.md`](docs/SATURN_HW_MAP.md) ·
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
| MAME | Available | 0.276, `saturn` driver (`sega/saturn.cpp`) + required BIOS |
| PyGhidra | Available | project venv at `tools/.venv` (pyghidra 3.2.0, capstone 5.0.9, py7zr) |
| Game dumps (USA, Japan, Undub) | **Present and verified** | `baserom/*.7z` → extracted to `baserom/<version>/`; all three hash-check (Gate 1) |
| SH-2 toolchain | **Available** | modern `sh-elf-gcc 13.3.0` + binutils 2.44 via `tools/sh-elf/setup.sh` (portable: unpacks the pinned Debian packages with `ar`+`tar` on hosts without dpkg) |
| Wine | **Available, 32-bit PE runs** | `wine 11.23` (Arch, WoW64-only: no `wine32`, no i386 multiarch) — probed, not guessed, by `tools/shc/setup.sh --check` |
| Original Sega compilers | **Both available** | Cygnus `2.7-96q3` (`tools/cc1/`) **and** Hitachi SHC `5.0r32` (`tools/shc/`, run via `tools/shc/cc.py`) — §6 decision now settled: **SHC** |
| `objdiff` / `asm-differ` | Not installed | `make verify` uses its own comparator and says so |

**Gate 0:** `make test` green with no game data. ✅ (36 tests, 2026-12-08; includes a real SHC compile through wine)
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
obvious orphan flow at the entry. ⬜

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

**Progress (2026-12-08):** 765 / 1 285 functions written as C
(41 794 / 200 766 code bytes, **20.8 %**), **24 byte-identical**.

Two passes, both split into batches so parallel workers never collide:

- `src/core/batch_00..15` — 406 functions, the smallest ones, written
  earlier; each of these keeps the evidence for its verdict in a header
  comment.
- `src/core/batch_16..31` — a second pass over 454 functions of 33-128 bytes
  (`work/audit/batch_NN.txt` lists each worker's assignment), produced by 16
  parallel workers. 376 of the 454 landed; the remaining 78 were skipped by
  the workers that ran out of budget, and are still listed as pending.
  These files cite the listing they came from in their header comment, but
  they are machine-written transcriptions: `DECOMPILED`, not reviewed.

Every file compiles for SH-2 and defines its symbol: `make verify` reports
0 errors over 782 files. The percentage counts exactly that.

The 24 byte-identical functions are what running the real compiler bought:
with `sh-elf-gcc 13` or Cygnus `2.7-96q3` the count is 9, with Hitachi
`SHC 5.0r32` it is 24 — 16 of them reproduced by no GNU compiler, and one
(`0x060BAB54`) reproduced only by GNU. Each of the 16 carries the evidence in
its file header.

**Gate 4 (per batch):** ✅ All 16 batches complete, every file compiles with
the GNU front end (**0 ERROR** there); 3 addresses are documented
`NON_MATCHING` stubs where the symbol table split a routine across entries.
Against SHC the same tree shows 177 `ERROR` — not source errors, but objects
`elfcnv.exe` refuses to convert (see `docs/TOOLCHAIN.md`).

---

## 5. Verification and dynamic oracle

- **Static (standard):** `tools/verify_func.py` compiles each function for
  SH-2 and compares bytes with the original, scoring with a longest common
  subsequence so that register numbering and instruction reordering do not
  count as differences. Only byte identity yields `MATCHING`.
- **Dynamic (when static matching is not enough):** MAME 0.276 exposes the
  `saturn` driver; its maturity for this title is **not verified** and must
  be checked (boot, VDP, CD) before depending on it. Behavioral-oracle
  alternatives: Mednafen, Yabause/Kronos, SSF. Useful captures: executed
  PCs, VDP1/VDP2/SCU register reads, RAM state on deterministic frames.
- Record the *golden vectors* that are used (input/output of pure
  functions) under `tests/` to prevent regressions.

**Measured verdict distribution over the 399 inspected functions:**
9 `MATCHING` (byte-identical) · 26 `CLOSE` (same operations, different
register numbering) · 195 `PARTIAL` · 168 `DIFFERS` (needs review) ·
3 `STUB`. Zero `ERROR`.

**Gate 5:** reproducible build (same hash with the same toolchain) and
verified coverage reported in the README. ⬜ — the README block is now
generated from `work/verify.json`, so a `MATCHING` claim that the tool did
not measure is downgraded automatically instead of being trusted.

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
   Still open: **no unit is byte-exact yet**, because a unit's pool is filled
   by all of its functions and most units have functions that are only
   `DECOMPILED`. Remaining work is body accuracy, not layout.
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
5. **Scope**: only `1ST_READ.BIN`, or also overlays/modules loaded into RAM?
   Overlays require capturing them at runtime (Phase 5).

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
