/* ROM 0x0603BE9C */
// @func 0x0603BE9C DECOMPILED
#include "sh2.h"

#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CF6 (*(u16 *)0x060A4CF6)
#define G_060A4D2A (*(u16 *)0x060A4D2A)
#define G_060A4D2E (*(u16 *)0x060A4D2E)
#define G_060A4D34 (*(u16 *)0x060A4D34)
#define G_060A4D38 (*(u16 *)0x060A4D38)
#define G_060A4D3A (*(u16 *)0x060A4D3A)
#define G_060A4D3E (*(u16 *)0x060A4D3E)
#define G_060A4D42 (*(u16 *)0x060A4D42)

/* Two-mode scroll adjustment driven by the signed word at 0x060A4D2A
 * (pool 0x0603BF04) against the word literal 0x0603BEF2 = 0xFF40 (-192):
 *
 *   cmp/gt r2,r3  ->  r3 > -192  =>  shift every coordinate by one step
 *   otherwise                    ->  set 0x060A4CF4 = 5 and 0x060A4CF6 = 6
 *
 * Stepping (16-bit adds, `mov.w` keeps only the low halfword):
 *   0x060A4D2A -= 16, 0x060A4D2E += 16, 0x060A4D34 -= 16,
 *   0x060A4D38 -= 16, 0x060A4D3A += 16, 0x060A4D3E -= 16, 0x060A4D42 += 16.
 * The 5/6 path is a single `bra` to the `rts`, with the second store in the
 * branch delay slot. */
void FUN_0603be9c(void)
{
    if ((s16)G_060A4D2A > -192) {
        G_060A4D2A = (u16)(G_060A4D2A - 16);
        G_060A4D2E = (u16)(G_060A4D2E + 16);
        G_060A4D34 = (u16)(G_060A4D34 - 16);
        G_060A4D38 = (u16)(G_060A4D38 - 16);
        G_060A4D3A = (u16)(G_060A4D3A + 16);
        G_060A4D3E = (u16)(G_060A4D3E - 16);
        G_060A4D42 = (u16)(G_060A4D42 + 16);
        return;
    }

    G_060A4CF4 = 5;
    G_060A4CF6 = 6;
}
