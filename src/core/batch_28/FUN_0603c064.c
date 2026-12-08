/* ROM 0x0603C064 */
// @func 0x0603C064 DECOMPILED
#include "sh2.h"

/* Scroll/cursor nudge driven by the halfword at 0x060A4D36.
 *
 * Whichever way the branch goes the halfword is re-read with mov.w (signed):
 * when it is above 32 (+16/+16/-16/-16/-16/+16 on the six halfwords below)
 * and when it is not, the single store 6 to 0x060A4CF4, which sits in the
 * `bra` delay slot.  All six fields are halfwords, so the adds wrap in 16
 * bits exactly as the original's mov.w/add/mov.w triples do. */
#define G_060A4CF4 (*(volatile s16 *)0x060A4CF4)
#define G_060A4D2C (*(volatile s16 *)0x060A4D2C)
#define G_060A4D30 (*(volatile s16 *)0x060A4D30)
#define G_060A4D32 (*(volatile s16 *)0x060A4D32)
#define G_060A4D36 (*(volatile s16 *)0x060A4D36)
#define G_060A4D3A (*(volatile s16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile s16 *)0x060A4D3E)

void FUN_0603c064(void)
{
    if (G_060A4D36 > 32) {
        G_060A4D2C += 16;
        G_060A4D30 += 16;
        G_060A4D32 -= 16;
        G_060A4D36 -= 16;
        G_060A4D3A -= 16;
        G_060A4D3E += 16;
    } else {
        G_060A4CF4 = 6;
    }
}
