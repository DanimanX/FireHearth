/* ROM 0x060B426C */
// @func 0x060B426C DECOMPILED
#include "sh2.h"

extern u32 FUN_060b7c68(u32 id);
extern u32 FUN_060b8176(void);

/* Allocates a node for the pair (b, c) after two argument checks; each early
 * exit is a tail call into FUN_060b7c68 with a fixed id, taken through
 * `jmp @r3` after `lds.l @r15+,pr` and the `mov.l @r15+,r14` pop in the delay
 * slot.
 *
 *   r13 = r5, r14 = r6 (both callee-saved, filled in the first two
 *   instructions and in the `bf/s` delay slot).
 *   a == 0        -> FUN_060b7c68(0x0504)  (`mov.w 0x60b42da,r4`, pool word
 *                  0x00000504 at 0x060B42DA)
 *   c <= 0        -> FUN_060b7c68(0x0503)  (`cmp/pl r14` / `bt`; pool word
 *                  0x00000503 at 0x060B42DC)
 *   otherwise     -> r4 = FUN_060b8176(); *(u32 *)(r4 + 12) = r13;
 *                   *(u32 *)(r4 + 16) = r14; return that pointer.
 * The two pool words are halfword loads (`mov.w`), so the ids are sign
 * extended 16-bit immediates. */
u32 FUN_060b426c(u32 a, u32 b, u32 c)
{
    u32 p;

    if (a == 0u)                            /* tst r4,r4 / bf/s */
        return FUN_060b7c68(0x0504u);       /* mov.w 0x60b42da,r4 */

    if ((s32)c <= 0)                        /* cmp/pl r14 / bt */
        return FUN_060b7c68(0x0503u);       /* mov.w 0x60b42dc,r4 */

    p = FUN_060b8176();                     /* jsr @r3 */
    *(volatile u32 *)(p + 12) = b;          /* mov.l r13,@(12,r4) */
    *(volatile u32 *)(p + 16) = c;          /* mov.l r14,@(16,r4) */
    return p;                               /* r0 is the callee's result */
}
