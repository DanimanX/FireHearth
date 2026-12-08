# Toolchain and *matching* rules

## 1. Target compilers

A build is *matching* only if it reproduces the original binary byte for
byte. That requires the compiler the game was built with:

1. **Cygnus `2.7-96Q3`** — `sh-elf-gcc` / `cc1-native`, Sega's official
   Saturn SDK compiler. The most likely candidate for a 1995 Sega title.
2. **Hitachi SHC `v5.0` / `v5.1`** — common in Japanese third-party titles
   (Capcom, Psikyo, Sega AM). Particularities:
   - it shares *literal pools* across adjacent functions of the same TU;
   - under `-O0` it allocates temporary registers (`r0`–`r3`) sequentially
     across the functions of a TU, so function order in the file matters;
   - its prologues/epilogues differ from GCC's.

This repository ships **neither** (they are proprietary and not
redistributable), and neither is installed on the development machine.

### What is available: a local GCC 13 for SH-2

`tools/sh-elf/setup.sh` downloads the Debian packages `gcc-sh-elf`,
`binutils-sh-elf` and `libnewlib-sh-elf-dev`, unpacks them under
`tools/sh-elf/` (no root needed) and creates the aliases this GCC looks
for. Measured result: `sh-elf-gcc 13.3.0`, working `-m2 -mb`.

**It is not the game's compiler.** It targets the real SH-2 and performs
the same operations, but picks different registers and a different
instruction order. Measured on two trivial functions from the game:

| Function | Original | GCC 13 | Result |
|---|---|---|---|
| `0x06005410` (`*p = 0`) | `mov #0,r3` / `rts` / `mov.l r3,@r4` | `mov #0,r1` / `rts` / `mov.l r1,@r4` | same operations, different register |
| `0x06006036` (`byte = 0`) | `mov` / `mov.l` / `rts` / `mov.b` | `mov.l` / `mov` / `mov.b` / `rts` | same operations, different order |

The project therefore keeps two separate states and **never** conflates
them:

- `MATCHING` — identical bytes. Only reachable with the original compiler.
- `DECOMPILED` — C written from the disassembly, compiles for SH-2, and was
  reviewed by hand; the available compiler does not reproduce the encoding.
- `NON_MATCHING` — a stub or a body known to be wrong. Does **not** count
  as decompiled.

`tools/verify_func.py` is the mechanical arbiter: it compiles each function,
extracts its bytes and compares them with the original using a longest
common subsequence (so register numbering and instruction reordering do not
count as differences). It keeps register constants (`r0`, `r15`, `pr`,
`gbr`, `sr`) literal because those do change semantics.

```bash
tools/sh-elf/setup.sh          # once, ~100 MB
make verify                    # compile and compare every function in src/
make inspect ADDR=0x06004000   # disassembly with literals resolved
```

### With the original compiler

If a Cygnus `2.7-96Q3` or an SHC 5.x shows up, point the build at it:

```bash
make build SH_CC=/path/to/sh-elf-gcc
```

and the standard goes back to byte-for-byte.

## 1b. The original compiler is available

The claim that the 1995/1996 compiler is unobtainable turns out to be wrong
for the GNU side: Sega's DTS CD of November 1996 shipped
**`GNU C version cygnus-2.7-96q3 SOA-960904`**, and
[`sozud/saturn-compiler-repro`](https://github.com/sozud/saturn-compiler-repro)
reconstructs it from the released source archive, verifying the result
against the historical stripped COFF payload
(`sha256 19f331ec…b239283`). That build is the real compiler, not an
approximation.

```bash
tools/cc1/setup.sh            # fetch + verify the x86-64 binary (works anywhere)
tools/cc1/build_native.sh     # or build it from source for this host
make verify CC1=1             # diff every function using the original cc1
```

What this project did:

- fetched `cc1-native64` v1.0.0 and checked its published SHA-256;
- since this machine is aarch64, it also **built the compiler from source
  for aarch64** (`tools/cc1/build_native.sh`, 73 lines, source archive
  checksum-verified). The recipe keeps upstream's `--host=i386-pc-linux` so
  GCC 2.7's host-wide integer model stays 32-bit, and only swaps the
  *building* compiler. The aarch64 binary produces **byte-identical
  assembly** to the x86-64 build on the same input, and is ~7× faster than
  running that one under qemu-user (0.53 s vs 3.75 s for 20 files;
  29 s vs ~7 min for the whole tree).

### A reproducible bug in the 1996 compiler

`cc1` segfaults in its delayed-branch scheduler on loops whose body is a
bare pointer increment. Smallest reproducer:

```c
typedef unsigned char u8;
u8 *f(u8 *d) { while (*d) d++; return d; }
```

Measured at `-O1`, `-O2`, `-O3` (rc 139) and avoided by
`-fno-delayed-branch` at every level; `-O0` does not crash. Rewriting the
loop as `for(;;)`, `do/while`, or with a hoisted pointer all still crash, so
this is a compiler bug rather than a source-shape problem. `tools/
verify_func.py` retries such files with `-fno-delayed-branch` and marks them
as degraded (delay slots not filled) instead of failing the batch.

## 1c. Hitachi SHC: how to run it, and where it runs

SHC ships as 32-bit Windows PE executables (`shc.exe`, `shcgen.exe`,
`shcasm.exe`, `asmsh.exe`, `asmsh.exe`), not as ELF binaries and not as
source. `tools/shc/setup.sh` fetches release `shc-v5.0r32` from the decomp.me
compiler archive and verifies its SHA-256
(`21f26227…d713fdf5`); `tools/bin/shc.sh` runs it from Unix.

### On an x86-64 host (the straightforward case)

wine32 executes the PE **natively** — no emulation layer, no qemu, no
proot, no box64. That is the supported path and it is three commands:

```bash
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install wine32:i386
tools/shc/setup.sh                  # fetch + verify SHC
tools/bin/shc.sh --check            # should report wine + wine32 present
```

Then the calibration matrix runs the real compiler:

```bash
python3 tools/calibrate.py --matrix
```

The matrix compiles the whole `src/` tree with gcc-13, with cygnus-2.7-96q3
and with each real SHC flag combination, and prints, per compiler:

- how many functions come out **byte-identical** to the retail binary,
- the destination register distribution of PC-relative literal loads,
- the share of `rts` with a real instruction in the delay slot.

The retail binary's own numbers are printed last as the target to hit.

```
$ python3 tools/calibrate.py --matrix        # on this ARM host, SHC skipped
compiler           identical   rts fill   pool loads
gcc-13               9/403      51%        {'r1': 57.4, 'r2': 14.5, ...}
cygnus-2.7-96q3      9/403      52%        {'r1': 53.7, 'r2': 15.4, ...}
shc                  skipped: SHC runtime unavailable on aarch64
RETAIL BINARY         -         81%        {'r3': 35.7, 'r2': 21.2, 'r1': 9.9, ...}
```

### On an aarch64 host (what this machine could not do)

The PE has to be emulated, and nothing here worked end to end. Measured,
one attempt per row, so the next person does not repeat them:

| Approach | Result |
|---|---|
| `qemu-i386` + unpacked i386 wine | wine starts (`wine-10.0`), but cannot start `wineboot`: its loader `execve`s itself and qemu cannot run the result (`Exec format error`) |
| native `wine-preloader` shell wrapper around qemu | wine re-execs itself again, then fails with `could not exec the wine loader` |
| `unshare -Ur -m` + bind-mounted sysroot so wine's compiled-in `/usr/lib/.../wine` exists | wine starts and finds its module directory; dies at the same loader re-exec |
| `WINELOADERNOEXEC=1` | no observable effect in wine 10 (the variable is gone; `grep` finds no reference in the loader) |
| Debian `wine64` (amd64) + qemu-x86_64, i386-windows DLLs present | `wineserver doesn't support the 8664 architecture` — it is told the server arch is 64-bit but refuses the client |
| `box64` + amd64 wine 10 | wine 10.0 responds to `--version`; `wineboot` still ends with the same wineserver architecture error |
| `proot -R -q qemu` | `SIGSEGV` inside proot on both i386 and amd64 sysroots |

What would settle it: an x86-64 host (any of the above is unnecessary there),
or a box64 build with its 32-bit half (`box86`) together with a wine version
that still accepts `WINELOADER`. Neither was available here.

### Which SHC release?

`tools/version_signatures.py` searches the retail image for evidence:

```
$ tools/version_signatures.py
toolchain markers
  SEGA             1 hit(s) at 0xA4B54
SHC object-container magic
  none (no verbatim SHC object inside the image)
library entry-point symbols left in the image
  prefix SP2    19 symbol(s): SP2INITIAL, SP2SETGOURTBL, SP2SETLOOKUPTBL, ...
```

Three things follow, and no more than three:

1. **No compiler marker survives.** No `SHC`, `Hitachi`, `SOA-`, `cygnus`,
   `GNU C`, `gcc2_compiled`, `asmsh`, `shcgen` or `shcasm` string anywhere in
   the 835 584 bytes. The image is stripped, so this rules nothing in or out;
   it does mean a version cannot be read off the binary.
2. **No SHC object container is embedded.** No `LTOFF`, `FFOTL` or `R0FF`
   magic, so no intermediate object was shipped verbatim.
3. **SGL is statically linked.** 19 `SP2*` entry points are present by name
   (`SP2INITIAL`, `SP2SETCHAR`, `SP2LOCALCOORD`, `SP2USERCLIP`, …). That is
   the Sega Graphics Library, which is what the compiler-version question
   really depends on: SGL's own build date constrains the SHC release more
   than the game code does.

Given the measured code shape (r3-first register allocation, 81% delay-slot
fill) the compiler is SHC-family. Pinning 5.0r32 versus 5.1x needs a
positive hash match of the linked SGL object against a known SHC build, which
requires SHC to run first. Until then, `config/versions.json` does not claim
a compiler release, and the README does not either.

## 2. Compiler flags

Starting point (adjust per TU until the prologue matches):

```
-m2 -mb -O2 -fomit-frame-pointer -fno-builtin -nostdlib
```

Notes:

- `-m2` selects SH-2; `-mb` selects big-endian.
- The SDK often used `-O2`/`-O3`; small functions may need `-O1`.
- Avoid `-mrelax`/`-fPIC` unless the binary uses them.
- Section and function order inside a TU must mirror the original (pools are
  shared).

## 3. Verification rules

1. **Delay slots:** the instruction after `bra`, `bsr`, `bt/s`, `bf/s`,
   `jmp`, `jsr`, `rts` belongs to the function. If the compiler emits a
   `nop` where the original does useful work (or vice versa), the function
   is not matched even if everything else lines up.
2. **Literal pools:** `.align 4`, constant order and `mov.l @(disp,pc)`
   offsets must agree. A reordered literal shifts the whole pool and breaks
   the match.
3. **Function pointers and jump tables:** emitted as `.long` and must point
   at the same addresses.
4. **Compare each function separately**, not whole files, so the first
   divergence is isolated.
5. **Markers in `src/`:**
   ```c
   // @func 0x06004000 MATCHING
   ```
   `make coverage` counts `MATCHING` as verified and `DECOMPILED` as
   decompiled to C.

### Which compiler built this game?

`tools/fingerprint.py` measures code shape, and `tools/calibrate.py` builds
the same C corpus with each compiler we can run, so the comparison is
empirical. On 600 functions of the USA executable:

| Signal | Retail binary | gcc-13 | cygnus-2.7-96q3 |
|---|---|---|---|
| literal load destination | **r3 36%**, r2 21%, r1 10% | r1 78% | r1 71% |
| first scratch register | **r3 44%**, r0 36% | r1 42%, r0 58% | r1 32%, r0 64% |
| `rts` delay-slot fill | 81% | 75% | 77% |
| r14 frame-pointer prologues | 0 | 0 | 0 |

Neither GNU compiler reproduces the retail register habits: both load
literals into `r1` in roughly three quarters of cases, while this binary
does so in one tenth. Hitachi **SHC** is the compiler that allocates `r3`
first and fills delay slots aggressively, which is what these numbers show.

Consequence for this repository: **verifying against Cygnus is a partial
oracle.** It is the genuine 1996 Sega toolchain and therefore useful, but if
the title was built with SHC, byte-identical output is not reachable with it.
`make verify CC1=1` currently reaches 9 byte-identical functions — the same
count as modern GCC 13 — which is consistent with that.

### Measured verdict distribution

Over the 399 functions inspected on 2026-12-08:

| Verdict | Count | Meaning |
|---|---:|---|
| `MATCHING` | 9 | byte-identical — the only proof of equivalence |
| `CLOSE` | 26 | same operations in the same order, different register numbers |
| `PARTIAL` | 195 | recognisable overlap |
| `DIFFERS` | 168 | low similarity; reviewer attention required |
| `STUB` | 3 | documented `NON_MATCHING` where the symbol table split a routine |
| `ERROR` | 0 | every file compiles and defines its symbol |

Two artefacts inflate `DIFFERS` and were fixed in the tool while measuring:
GCC emits a per-function literal pool inside the symbol's extent (now trimmed
before scoring), and `objdump` renders pool targets as `18 <sym+0x18>`
without a `0x` prefix (now normalised to `ADDR`). A short symbol extent in
`config/symbols.txt` — several entries end mid-routine and leave a dead pool
inside the range — still costs points and cannot be fixed from C.

## 4. Diff tools

- **objdiff** (Rust) — recommended; `config/objdiff.json` already points at
  the reference binary and the linked ELF. Typical install:
  `cargo install objdiff-cli` (needs network).
- **asm-differ** (Python) — alternative; compare the `objdump` output of the
  rebuilt object against `asm/`.
- The built-in `tools/verify_func.py` needs nothing beyond the local SH
  toolchain and reports per-function verdicts; `make verify` uses it.

## 5. Recommended starting strategy

1. Compile a trivial leaf function (a getter, say) with both candidate
   compilers and compare prologue and pools against the binary. That
   decides Cygnus vs SHC without decompiling anything.
2. Fix the boot TU (`_start`, VDP/SCU init) and confirm the observed calling
   convention.
3. Work leaves → utilities → subsystems, keeping each function in a small
   `.c` with its `@func` marker.
