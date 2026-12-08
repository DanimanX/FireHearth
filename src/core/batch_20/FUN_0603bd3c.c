/* ROM 0x0603BD3C */
// @func 0x0603BD3C DECOMPILED
#include "sh2.h"

#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile u16 *)0x060A4CF6)
#define G_060A4D20 (*(volatile s32 *)0x060A4D20)

/* Publishes one of four (code, index) pairs, selected by the low half of the
 * argument (`extu.w r4,r0`, then `cmp/eq` against 4, 6 and 8):
 *
 *   mode 4: G_060A4D20 > 0 ? (14, 1) : (17, 2)     (`cmp/pl` on the word)
 *   mode 6: (20, 3)
 *   mode 8: (23, 4)
 *   other:  nothing
 *
 * The word at 0x060A4CF4 receives the code and the one at 0x060A4CF6 the
 * index; the index is written from r3 (1, 2, 3, 4) through a `bra` delay
 * slot shared by the three cases (`mov.w r3,@r5` at 0x0603BD68/0x0603BD7A).
 * Every constant in the listing is an immediate (`mov #14`, `mov #17`,
 * `mov #20`, `mov #23`), no pool words are involved. */
void FUN_0603bd3c(u32 mode)
{
    u16 m = (u16)mode;

    if (m == 4) {
        if (G_060A4D20 > 0) {
            G_060A4CF4 = 14;
            G_060A4CF6 = 1;
        } else {
            G_060A4CF4 = 17;
            G_060A4CF6 = 2;
        }
    } else if (m == 6) {
        G_060A4CF4 = 20;
        G_060A4CF6 = 3;
    } else if (m == 8) {
        G_060A4CF4 = 23;
        G_060A4CF6 = 4;
    }
}
