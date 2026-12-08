/* ROM 0x06009166 */
// @func 0x06009166 DECOMPILED
#include "sh2.h"

/* Allocates a 36-byte block from pool 2, hangs on failure, clears it, and
 * returns it:
 *   p = FUN_06006664(36, 2);        (`mov #2,r5`, `mov #36,r4`)
 *   if (p == 0) { ... }             (see below)
 *   FUN_06055fbc(p, 0, 36);         (r5 = 0, r6 = 36; memset-like, but it is
 *                                    the SDK's own routine)
 *   return p;
 *
 * The failure block is a pair of deliberate spin traps:
 *   `mov.l r3,@-r15` pushes one word (the pool constant 0x060A7620) as a
 *   stack argument and `jsr` calls FUN_06042e00; then `add #4,r15` drops it
 *   and FUN_06042e04 is called with no arguments. Both targets are
 *   `bra <self>` (see src/core/batch_00/FUN_06042e00.c): they never read
 *   their arguments and never return. The read of r0 in the enclosing
 *   expression is therefore unreachable, and the pushed constant is dead -
 *   which is why the calls are written without that argument here. */
extern void *FUN_06006664(s32 size, u32 pool);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void *FUN_06055fbc(void *p, u8 value, u32 count);

void *FUN_06009166(void)
{
    void *p = FUN_06006664(36, 2);

    if (p == 0) {
        FUN_06042e00();
        FUN_06042e04();
    }
    FUN_06055fbc(p, 0, 36);
    return p;
}
