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
`shcasm.exe`, `asmsh.exe`, `elfcnv.exe`), not as ELF binaries and not as
source. `tools/shc/setup.sh` fetches release `shc-v5.0r32` from the decomp.me
compiler archive and verifies its SHA-256
(`21f26227…d713fdf5`); `tools/shc/cc.py` is the driver that makes it behave
like a Unix compiler.

### On an x86-64 host (measured, 2026-12-08)

This host runs the PE **natively**. What it needed was less than this document
previously claimed, and the previous version of `tools/shc/setup.sh` was
wrong about it:

```bash
# Arch: one package, no i386 multiarch, no wine32:i386
sudo pacman -S wine
# Debian/Ubuntu:
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install wine32:i386

tools/shc/setup.sh        # fetch + verify SHC (probes wine, does not guess)
tools/shc/setup.sh --check
tools/shc/cc.py --help    # the driver
```

```
$ tools/shc/setup.sh --check
host arch    : x86_64
shc.exe      : /PROCESOS/FireHearth/tools/shc/bin/shc.exe (77312 bytes)
runtime      : wine-11.23
32-bit PE    : runs (probe: wine cmd /c echo)
```

Wine 11.23 on Arch is a **WoW64-only** build: there is no
`/usr/lib/i386-linux-gnu/wine` and no `wine32` binary at all, yet i386 PE code
runs. The old check looked for those paths and printed
`wine32 MISSING -> sudo apt install wine32:i386` on a host where SHC worked
perfectly. It is now a probe (start `wine cmd /c echo` and read the answer),
not a path lookup.

### What SHC needs before it will compile anything

Five findings, each one measured, each one fatal in turn. `tools/shc/cc.py`
handles all five; they are listed so the next person recognises the error code
instead of rediscovering it:

| Symptom | Cause | Fix in `cc.py` |
|---|---|---|
| `(0) : 3321 (F) Illegal environment variable` | needs `SHC_LIB` (its `.msg`/back-end directory) and `SHC_TMP` (a writable scratch dir), **both as Windows paths** | sets both per run |
| `(0) : 3305 (F) Invalid command parameter` | rejects a drive-qualified path in `-objectfile=` | runs with cwd = scratch dir, bare file names |
| `2500 (E) Illegal token "/"` | its preprocessor has no `//` comments and no `#` line markers | preprocess with `sh-elf-gcc -E -P` first |
| `2500 (E) Illegal token "int"` after `inline` | the 1998 front end has no `inline` keyword (5.0r32 **and** 5.1r13) | `inline` is stripped |
| `2102 (E) Illegal type combination` | no 64-bit integers: `long long` is not a type (5.0r32 **and** 5.1r13) | `long long` → `long` |

`cc.py` reports every source it had to adapt, so a verification run never
silently compares something other than the file on disk:

```
$ tools/shc/cc.py -optimize=1 -speed src/core/batch_00/FUN_06005410.c -o /tmp/f.o
shc: adapted inline x6, long long x2 for FUN_06005410.c
```

Those six `inline`s and two `long long`s come from `include/sh2.h`, whose
`sh2_rd*`/`sh2_wr*` helpers are `static inline` and which typedefs `u64`.
Neither is used by any function in `src/` (`grep` finds no caller), so
stripping them changes no compiled function — checked, not assumed.

### Getting an object out of SHC: two routes

SHC writes Hitachi SYSROF objects. There are two ways to turn them into
something a Linux tool can read, and they do not cover the same files.

**Route `object`** — `elfcnv.exe`, the converter that ships with SHC:

```
shc.exe  ->  tu.o (SYSROF)  ->  elfcnv.exe  ->  tu.elf (ELF32, EM_SH)
```

**Route `as`** — ask SHC for assembly instead and assemble it with GNU as:

```
shc.exe -code=asmcode -> tu.src (Hitachi syntax)
  -> tools/shc/shc_asm.py (translate)  -> tu.s (GNU syntax)
  -> sh-elf-as                         -> tu.o (ELF32, EM_SH, relocations)
```

`tools/shc/cc.py` implements both (`--route object|as`) and the verifier uses
`as` by default (`SHC_ROUTE=object` to switch back).

#### Why the second route exists: `elfcnv.exe` cannot relocate

`Unknown relocation type` is fatal for any object that references an external
symbol or another section's address — that is, for almost everything that
calls another function or touches a global. Measured on this tree: **226 of
406** files convert through `elfcnv`, **177** do not. The `as` route has no
such limit: `sh-elf-as` is a real assembler.

| Route | files with a verdict | ERROR |
|---|---:|---:|
| `object` (`elfcnv`) | 226 | 177 |
| `as` (GNU as) | **405** | **1** |

The single remaining error is a source-level incompatibility, not a toolchain
one: `FUN_0602cde0.c` uses GCC inline assembly (`__asm__("stc vbr,%0")`) and
SHC has no such construct. `make verify` with the GNU front end reports that
function normally, so it is not lost.

#### Proof the two routes agree

Before trusting the `as` route, every one of the 406 files was compiled both
ways and the `.text` bytes compared:

| Outcome | Files |
|---|---:|
| byte-identical between routes | 185 |
| differ only by GNU as's trailing alignment `nop` (`0009`) | 44 |
| no `elfcnv` object to compare (the 177) | 176 |
| SHC rejects the source (inline asm) | 1 |

Zero differences other than the padding nop. The verifier strips trailing
`nop`s anyway, so an `as`-route verdict and an `object`-route verdict mean the
same thing.

#### Two quirks of `elfcnv.exe` that still matter

1. **It exits 1 when it succeeds.** `ELFCNV successful` is printed and the
   process still returns 1, so the exit status is useless; `cc.py` tests for
   the output file instead.
2. **It writes a little-endian ELF container around big-endian code**
   (`EI_DATA=1`, `e_machine=0x002A`). The code bytes are correct — which is
   why byte comparison works — but `objdump` decodes every word backwards
   (`not r6,r3` for `67 63`). `tools/verify_func.py --frontend shc` therefore
   disassembles SHC objects with capstone in big-endian mode. Before that fix
   the verifier reported 202 DIFFERS; after it, 26.

The `as` route does not have either quirk: GNU as writes a proper big-endian
EM_SH object.

### What the Hitachi linker would have offered, and why it is not used

The package also ships `LNK.EXE` (H-series linkage editor) and `rof2bin.exe`
(SYSROF → binary). Both were tried, and neither replaces the route above:

- `LNK.EXE` reads its subcommands from **stdin** and needs a terminating
  `EXIT` line; without it the link aborts with `** 326 CANNOT READ`. With it,
  `INPUT tu.OBJ` / `OUTPUT out.abs` links and produces a SYSROF *module*.
- That module is not a relocation-free artifact: `elfcnv.exe` rejects it
  (`Invalid input file format`), and `rof2bin.exe` dies with
  `cannot open file \s6o` on every argument form tried — it mangles the file
  name, which looks like a DOS-era path handling bug under wine rather than a
  usage error.
- Linking also requires a **complete** picture of the image: undefined symbols
  from functions not yet decompiled stop the link (`UNDEFINED SYMBOL`), so it
  cannot be used while 95 % of the code is still missing.

The `as` route needs none of that, so that is what the project uses. The
`LNK.EXE` findings are recorded here so nobody repeats the experiment.

### Speed: wine start-up is 3.8 s per process when output goes to a pipe

Measured on wine 11.23:

| stdout/stderr | `wine cmd /c echo` |
|---|---|
| pipe (`subprocess.PIPE`) | 3.8 s |
| file / terminal | 0.05 s |

`cc.py` runs two PE programs per file, so this decided between ~8 s and ~0.4 s
per function — 50 minutes versus 3 minutes for the whole tree. `_capture()`
redirects to a temporary file.

### The calibration matrix, with SHC actually running

```bash
python3 tools/calibrate.py --matrix
```

```
compiler           identical   samecode rts fill  pool loads
  gcc-13             9/403 identical (  9 same code), pool->{'r1': 57.4, ...}, rts fill 51%
  cygnus-2.7-96q3    9/403 identical (  9 same code), pool->{'r1': 54.2, ...}, rts fill 48%
  shc               24/402 identical ( 24 same code), pool->{'r3': 40.7, ...}, rts fill 74%
  shc               24/402 identical ( 24 same code), pool->{'r3': 41.2, ...}, rts fill 74%
  shc                3/402 identical (  3 same code), pool->{'r3': 47.1, ...}, rts fill  0%
compiler           identical   samecode rts fill  pool loads
RETAIL BINARY      -              81        % {'r3': 35.7, 'r2': 21.2, 'r1': 9.9, ...}
```

The three SHC rows are `-O1 -speed`, `-O1 -size` and `-O0`. Two things follow:

- **SHC is the compiler family.** 24 byte-identical functions against 9 for
  both GNU compilers, and `-O0` collapses to 3 with an `rts` delay-slot fill
  of 0% where the retail binary fills 81%.
- **The flag sweep is flat.** `-size`, `-inline`, `-noloop` and `-macsave=0`
  produce identical counts on a 120-file subset (19/85 each), so the remaining
  difference is not an optimisation flag: it is translation-unit layout.

The register habit is now measurable over the whole tree, and it lands almost
on top of retail:

| literal load destination | retail | SHC `-O1 -speed` |
|---|---:|---:|
| `r3` | 35.7% | 40.7% |
| `r2` | 21.2% | 23.2% |
| `r1` | 9.9% | 9.6% |
| `rts` delay-slot fill | 81% | 74% |

(The same numbers on the 226 `elfcnv`-comparable subset alone were `r3` 28.1%
/ `r2` 24.6% / `r1` 14.5% — the subset biased every SHC figure. This is why
the `as` route mattered for the measurement, not only for coverage.)

`tools/verify_func.py --frontend shc` puts the same measurement through the
project's own verifier, which is the number the README quotes:

```
$ make verify SHC=1
summary: CLOSE=49, DIFFERS=48, ERROR=1, MATCHING=24, PARTIAL=281, STUB=3
byte-identical: 24/406 (5.9%) · needs review (DIFFERS): 48
```

Of those 24, **16 are byte-identical only under SHC** and 8 match under every
compiler; exactly one (`0x060BAB54`) matches under GCC and not under SHC.

### What still does not match, and why it is the pool

SHC shares **one literal pool per translation unit**. A function compiled on
its own therefore puts its pool words at a different `mov.l @(disp,pc)`
distance than the retail build did, and the displacement changes even when the
instructions are identical. Measured on `0x06006036`:

```
retail    e300 d228 000b 2230     mov #0,r3 / mov.l @(0xA0,pc),r2 / rts / mov.l r2,@r0
ours      d201 e300 000b 2230     mov.l @(0x4,pc),r2 / mov #0,r3 / rts / mov.l r2,@r0
```

The pool word for `0x06006036` sits at `0x060060DC` — `0xA0` bytes after the
instruction — because the original TU also held the small functions that
follow it. Compiled alone, the pool sits 4 bytes ahead. To match, the sources
must be grouped into the **original translation units**, not one file per
function. `calibrate.py` reports such cases as *same code* separately from
*identical bytes*, so the two questions stay apart.

## 1d. Recovering the translation units

The displacement is not a guess: every PC-relative literal load names its pool
address outright, and capstone resolves it. So the pool blocks visible in the
image give the boundaries away.

```bash
tools/find_tu_bounds.py                 # report
tools/find_tu_bounds.py --tu 0x06006036 # explain one boundary
tools/find_tu_bounds.py --write         # regenerate config/splits.txt
```

The rule, after an audit of its two failure modes (2026-12-08):

1. **Only reachable instructions count as references.** A word that merely
   *decodes* as `mov.l @(disp,pc)` is not a load. Decoding a symbol's declared
   extent linearly turned pool data into instructions: about 15% of all loads
   and 370 pool words existed only that way. The decoder is now a recursive
   descent that honours delay slots — including the delay slots themselves,
   whose loads were missed at first (`bra L` / `mov.l @(disp,pc),r2` is a
   common SHC shape).
2. **The pool is the referenced words, and nothing else.** The old rule
   extended each block to the next function, which made one pool look 460
   bytes long where the image holds two pools separated by 592 bytes of code.
   The report now
   prints `referenced_end` (the pool) separately from `end` (the next
   function). The *cut* still goes at the next function: cutting right after
   the last referenced word measured 93.8% against 99.9%, because padding and
   unreferenced words that follow the pool belong to the unit that just ended.
3. **A boundary must not cut reachable code.** If the address after a pool is
   reachable from a function that starts before it, the pool is an
   *intermediate flush* inside one function — SHC emits these for large
   multi-way `switch` bodies — and not a boundary.
4. **TUs that read one pool merge.** Reads are clustered by contiguity (gaps
   of at most 16 bytes are one pool). A pool belongs to exactly one
   translation unit, so functions on both sides of a cut reading the same
   cluster mean the cut is wrong.

### Does the rule describe the actual binary?

For every literal load made by a reachable instruction, does its target fall
inside the TU the rule assigns to the *loading* function?

```
literal loads from reachable instructions : 8765
  target inside the loading TU's range    : 8765 (100.00%)
  target outside it                       :    0
```

### The three decoder bugs the audit found

The first version of this measurement reported 24 cross-TU loads out of 10 312
(and, before that, 91 out of 10 312). Both numbers were artefacts of the
control-flow walk, not properties of the image. Three bugs, each found by
disassembling a case that "should not" be reachable:

| Bug | Symptom | Effect |
|---|---|---|
| a delay slot was queued but the walk continued past it | after `bra L` the walk kept decoding linearly, straight through the literal pool that follows | 5 194 literals appeared to sit *inside code*, and pool words became fake `mov.l @(disp,pc)` instructions |
| `bt`/`bf` were given a delay slot | one instruction after every short branch was skipped | functions silently lost a path |
| a `bra` target was not followed | only `bt`/`bf` followed their target | `FUN_060b8198` reached 20 of its 270 bytes |

The SH-2 rule the walk now implements: `bra`/`braf`/`jmp`/`rts` end a path;
`bsr`/`bsrf`/`jsr` continue after the slot; **all** of those plus `bt/s`/`bf/s`
have a delay slot, and the slot is the last instruction of that path; plain
`bt`/`bf` have none and continue at `+2`. Every static transfer target is
followed, including `bra`.

After the fix, `FUN_060060e0` reports exactly the 8 literal loads that its
retail bytes contain, and no literal in the image points into code.

### The 0x060060E0 anomaly, explained

This unit reported displacements of `0x1FC` against `0x90` compiled, and was
recorded as "a pool ~500 bytes longer than its functions account for". It is
not a boundary error, and `0x1FC` is not anomalous: the unit
`[0x060060E0, 0x060064AC)` holds **two pools separated by 592 bytes of code**,
and 5 of its functions are missing from `config/symbols.txt`.

```
[0x060060E0,0x0600614C)  108 B  6 known functions
[0x0600614C,0x06006154)    8 B  MISSING: leaf, sets global = 1
[0x06006154,0x0600615C)    8 B  MISSING: leaf, sets global = 2
[0x0600615C,0x06006166)   10 B  MISSING: leaf, reads global -> boolean
[0x06006166,0x06006192)   44 B  FUN_06006166 (known)
[0x06006192,0x060061BA)   40 B  MISSING: wrapper, tail-call to 0x06006166
[0x060061BA,0x060062E0)  294 B  MISSING: head of a switch function
[0x060062E0,0x06006338)   88 B  pool A (22 words; 9 referenced by known fns)
[0x06006338,0x06006400)  200 B  switch body, entered by `bra` from 0x060061F6
[0x06006400,0x06006462)   98 B  shared epilogue, `rts` at 0x0600645E
[0x06006462,0x06006464)    2 B  filler
[0x06006464,0x060064AC)   72 B  pool B (18 words)
[0x060064AC, ...)               next unit
```

The word counts come from scanning every 2-byte offset in the range (the audit
view). The tool reports 36 B and 8 B for the same pools because it only counts
words a *known* function references — the rest are read by the missing
functions.

Three facts pin it down:

- **No jump table.** There is not one `braf`, `mova` or `bsrf` in the range;
  the `switch` is a `cmp/eq #N` + `bt` chain with a shared epilogue at
  `0x06006400`. So the gap is code, never data.
- **The three leaves are the pointer-only functions.** They have no
  `sts.l pr,@-r15` and end in `rts` + delay slot, and pool A holds their
  addresses as data (`0x060062E4 = 0x0600614C`, `0x060062F0 = 0x060061BA`,
  `0x060062FC = 0x06006154`). A function that is only ever called through a
  pointer leaves no `bsr` to find it.
- **Pool A sits inside one function**, and `bra 0x06006338` at `0x060061F6`
  jumps over it: an intermediate flush, exactly the case the reachability
  filter refuses to cut at.

`0x1FC` is therefore correct: `mov.l` at `0x060060E0`, PC `0x060060E4`, pool at
`0x060062E0`, `0x7F × 4 = 0x1FC`. The compiled `0x90` comes from compiling
only the 600 bytes of recovered functions instead of the 972-byte unit —
missing code, not a missing boundary. Grouping cannot fix it until those five
functions are written.

### What each refinement is worth

Measured on the image, one change at a time:

| Variant | TUs | pool refs inside own TU |
|---|---:|---:|
| cuts straight from pool ends, no filters | 484 | 99.93% (6 strays) |
| + reject a cut whose next function is reachable | 484 | 99.93% (6 strays) |
| + reject a cut where the pool's own end is reachable | **480** | **100.00%** (0 strays) |
| + cluster merge (gap 32) | 475 | 100.00% (0 strays) |

The decisive filter is the second reachability test — the one on
`referenced_end`, not on `end`. It removes 4 cuts, and those 4 are the
intermediate-flush cases where a pool sits inside a function.

### The cluster merge is a guard, not a fix

Merging TUs that read one pool is implemented and kept, but on this image it
fires **0 times** at `CLUSTER_GAP = 16` and 5 times at 32 — and the metric
cannot tell the two apart (100.00% either way), because the reachability
filter already removed those cuts. The value stays at 16 because larger
windows would glue unrelated pools that happen to be emitted close together,
and nothing measured justifies that. It is there for images where a pool *is*
split by a symbol boundary, which this one no longer has after the walk fix.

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
empirical. Retail, on 600 functions of the USA executable; compilers, on the
project corpus:

| Signal | Retail binary | gcc-13 | cygnus-2.7-96q3 |
|---|---|---|---|
| literal load destination | **r3 36%**, r2 21%, r1 10% | r1 78% | r1 71% |
| first scratch register | **r3 44%**, r0 36% | r1 42%, r0 58% | r1 32%, r0 64% |
| `rts` delay-slot fill | 81% | 75% | 77% |
| r14 frame-pointer prologues | 0 | 0 | 0 |

SHC cannot run that corpus: its functions call external symbols, and a corpus
with relocations is exactly what `elfcnv.exe` refuses (see [1c](#sysrof--elf-elfcnvexes-three-quirks)). SHC is therefore measured on the real tree
instead, which is a stronger test anyway — `python3 tools/calibrate.py
--matrix`, 2026-12-08:

| Signal | Retail binary | gcc-13 | cygnus-2.7-96q3 | **shc -O1 -speed** |
|---|---|---|---|---|
| functions byte-identical | — | 9/403 | 9/403 | **24/226** |
| `rts` delay-slot fill | 81% | 51% | 52% | **73%** |
| literal load destination | **r3 36%**, r2 21% | r1 57% | r1 54% | **r3 28%**, r2 25% |

(The compiler columns differ from the table above because the basis differs:
here every function in `src/` is compiled as its own file, there a single
synthetic corpus is. The count of comparable functions also differs: 403 for
the GNU compilers, 226 for SHC, limited by `elfcnv.exe`.)

Neither GNU compiler reproduces the retail register habits: both load
literals into `r1` more than half of the time, while this binary does so in
one tenth. SHC is the family that allocates `r3` first and fills delay slots
aggressively, and on the same tree it turns **16 functions** byte-identical
that no GNU compiler in this repository can reproduce. Eight functions match
under all three compilers and exactly one (`0x060BAB54`) matches under GCC but
not under SHC.

Consequence for this repository: **verifying against Cygnus is a partial
oracle.** It is the genuine 1996 Sega toolchain and therefore useful, but the
title was not built with it. `make verify CC1=1` and plain `make verify` both
reach 9 byte-identical functions; `make verify SHC=1` reaches 24.

### Measured verdict distribution

Over the 406 annotated functions, as reported by `make verify SHC=1` on
2026-12-08 (the numbers in [1c](#sysrof--elf-elfcnvexes-three-quirks)
explain the `ERROR` column):

| Verdict | Count | Meaning |
|---|---:|---|
| `MATCHING` | 24 | byte-identical — the only proof of equivalence |
| `CLOSE` | 35 | same operations in the same order, different register numbers |
| `PARTIAL` | 141 | recognisable overlap |
| `DIFFERS` | 26 | low similarity; reviewer attention required |
| `STUB` | 3 | documented `NON_MATCHING` where the symbol table split a routine |
| `ERROR` | 177 | SHC compiled it, `elfcnv.exe` cannot convert the object (relocations) — no verdict is possible |

For comparison, the same verifier against modern GCC 13 gives
`MATCHING=9, CLOSE=26, PARTIAL=198, DIFFERS=170, STUB=3, ERROR=0`: SHC both
raises the verified count and shrinks the review pile, on a smaller number of
comparable functions.

Two artefacts that inflated `DIFFERS` were fixed in the tool while measuring:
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
