# src/ — C source of the decompilation

One file per function (or per small translation unit), named after the
symbol it contains, mirroring the layout you choose in `asm/`.

Every file must open with the routine's ROM address so `make coverage` can
measure progress:

```c
/* ROM 0x06004000 */
// @func 0x06004000 MATCHING
#include "game.h"

/* Signature follows the SH-2 ABI: r4-r7 = args 1-4, r0 = return value,
 * r8-r13 callee-saved. Extra args are read from the stack. */
s32 vdp1_init(void *vram, u16 mode) {
    ...
}
```

Rules:

- `MATCHING` only after `make verify` (or objdiff) shows a byte-identical
  function. Otherwise use `NON_MATCHING` and describe the residual diff in
  a comment.
- Keep the declaration order inside a TU identical to the original when the
  function came from an SHC translation unit: SHC shares literal pools and
  allocates `r0`-`r3` sequentially across functions of the same file, so
  reordering breaks the match.
- Do not add `static inline` helpers that the original did not have: they
  change codegen. Use macros or real functions that match the binary.
- Include only `include/*.h`; no libc. `-nostdlib -ffreestanding` is used.
- Control-register access (`stc sr` / `ldc sr` / `stc vbr`) has no C
  equivalent and `sh2.h` wraps none of it, so those few routines use GCC
  inline assembly: 14 files do. They compile and verify with the GNU front
  end; Hitachi SHC has no `__asm__` at all, so `make verify SHC=1` reports
  them as `ERROR` (15 including `FUN_0602cde0`). That is a dialect
  limitation, not a defect in the C — but it means those functions can never
  be byte-matched with SHC until the accesses move into a helper.

Suggested layout as the project grows:

```
src/
├── boot/          _start, SCU/SMPC init, VBlank handlers
├── video/         VDP1 sprite ops, VDP2 scroll/rotation
├── sound/         SCSP driver, sequence playback
├── input/         SMPC peripheral reads
├── cd/            CD Block loaders, overlay streaming
├── game/          scene state machine, script/scenario interpreter
└── util/          memory, math, string helpers
```
