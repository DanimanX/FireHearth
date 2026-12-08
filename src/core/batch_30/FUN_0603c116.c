/* ROM 0x0603C116 */
// @func 0x0603C116 DECOMPILED
#include "sh2.h"

/* Decrements a countdown word and re-arms two timing cells.
 *   r2 = word literal 0x0603C152 = 0xFF40 (-192), r3 = *(u16 *)0x060A4D50
 *   (pool 0x0603C180), `cmp/gt r2,r3` is signed:
 *     if (v > -192) { *(u16 *)0x060A4D50 = v - 16; return; }
 *   otherwise, with `cmp/pl` on the word at 0x060A4D20 (pool 0x0603C184):
 *     if (*(s32 *)0x060A4D20 > 0) {
 *         *(u16 *)0x060A4CF4 = 14;      (pool 0x0603C158)
 *         *(u16 *)0x060A4CF6 = 1;       (pool 0x0603C178)
 *         FUN_0602C84C(0, 1);           (`jmp @r1`, r4 = r6 = 0 in the delay
 *                                        slot, r5 = r0 = 1; pool 0x0603C17C)
 *     } else {
 *         *(u16 *)0x060A4CF4 = 4;
 *         *(u16 *)0x060A4CF6 = 6;       (`bra` delay slot)
 *     }
 * The third branch and the `if` path share the `rts` at 0x0603C14E. */
extern u32 FUN_0602c84c(u32 a, u32 b);

void FUN_0603c116(void)
{
    s16 v = (s16)*(u16 *)0x060A4D50;

    if (v > -192) {
        *(u16 *)0x060A4D50 = (u16)(v - 16);
        return;
    }

    if (*(s32 *)0x060A4D20 > 0) {
        *(u16 *)0x060A4CF4 = 14;
        *(u16 *)0x060A4CF6 = 1;
        FUN_0602c84c(0, 1);
        return;
    }

    *(u16 *)0x060A4CF4 = 4;
    *(u16 *)0x060A4CF6 = 6;
}
