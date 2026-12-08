/* ROM 0x0603C1FC */
// @func 0x0603C1FC DECOMPILED
#include "sh2.h"

/* Counts one counter down and, at the bottom, re-arms one of two field pairs.
 *   v = *(s16 *)0x060A4D60;
 *   if (v > -192) {              (`cmp/gt` against pool word 0x0603C278 =
 *                                0xFF40, sign-extended = -192)
 *       *(s16 *)0x060A4D60 = v - 16;
 *       return;
 *   }
 *   if (*(u16 *)0x060A4D08 == 0) {  (`mov.w @r3,r1` / `tst`)
 *       *(u16 *)0x060A4CF4 = 26;
 *       *(u16 *)0x060A4CF6 = 5;     (store sits in the `bra` delay slot)
 *   } else {
 *       *(u16 *)0x060A4CF4 = 4;     (store sits in the `bra` delay slot)
 *   }
 * All five cells are separate 16-bit globals in High Work RAM; 0x060A4CF4 and
 * 0x060A4CF6 are adjacent words and are probably one 4-byte record, but no
 * second reference ties them together (typ., mode?). Nothing returned. */
#define G_060A4D60 (*(volatile s16 *)0x060A4D60)
#define G_060A4D08 (*(volatile u16 *)0x060A4D08)
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile u16 *)0x060A4CF6)

void FUN_0603c1fc(void)
{
    s16 v = G_060A4D60; /* `mov.w @r4,r0`: the cell is read exactly once */

    if (v > -192) {
        G_060A4D60 = v - 16;
        return;
    }
    if (G_060A4D08 == 0) {
        G_060A4CF4 = 26;
        G_060A4CF6 = 5;
    } else {
        G_060A4CF4 = 4;
    }
}
