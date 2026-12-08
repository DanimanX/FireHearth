/* ROM 0x060AC868 */
// @func 0x060AC868 DECOMPILED
#include "sh2.h"

/* Three-way update of the halfword at 0x060C263A (the pool pointer
 * 0x060C262C plus the `@(14,r5)` displacement):
 *
 *   mode 0: v &= 0x0FFF                       -- inline half 0x060AC89E
 *   mode 1: v  = (v & 0x0FFF) | 0x1000        -- inline half 0x060AC8A0
 *   mode 2: v  = (v & 0x0FFF) | 0x2000        -- inline half 0x060AC8A2
 *   other : nothing is loaded or stored
 *
 * and then, on every path including the default one, the first-use latch
 *
 *   if (*(u16 *)0x060C54D8 == 0) *(u16 *)0x060C54D8 = 1;
 *
 * (the same latch as FUN_0602a14c: `mov.l @r4,r2 / extu.w r2,r2 / tst`,
 * pool 0x060AC8C8).  The store of the updated halfword is in the `bra` delay
 * slot at 0x060AC89C.
 *
 * NOTE: symbols.txt gives 0x54 bytes, which stops at 0x060AC8BA inside the
 * `tst r2,r2` that guards the latch.  The real extent ends at the `rts` at
 * 0x060AC8C2; the latch store is reachable only through 0x060AC8B4. */
#define G_060C263A (*(volatile u16 *)0x060C263A)
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

void FUN_060ac868(u32 mode)
{
    u16 v;

    if (mode <= 2) {
        v = G_060C263A;
        if (mode == 0)
            v &= 0x0FFF;
        else if (mode == 1)
            v = (v & 0x0FFF) | 0x1000;
        else
            v = (v & 0x0FFF) | 0x2000;
        G_060C263A = v;
    }
    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}
