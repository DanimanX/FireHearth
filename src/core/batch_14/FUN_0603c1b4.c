/* ROM 0x0603C1B4 */
// @func 0x0603C1B4 DECOMPILED
#include "sh2.h"

/* Mirror image of FUN_0603c188: moves the pair 16 units up (third one down)
 * while the leader is above the lower limit, else latches mode 4.
 *   mov.w @r4,r3 / mov.w 0xFF38,r2 / cmp/gt r2,r3 / bt -> move branch
 * The limit word 0xFF38 is sign-extended by `mov.w`, i.e. -200. */
#define G_060A4D54 (*(volatile s16 *)0x060A4D54)
#define G_060A4D56 (*(volatile s16 *)0x060A4D56)
#define G_060A4D5A (*(volatile s16 *)0x060A4D5A)
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)

void FUN_0603c1b4(void)
{
    if (G_060A4D54 > -200) {
        G_060A4D54 -= 0x10;
        G_060A4D56 -= 0x10;
        G_060A4D5A += 0x10;
    } else {
        G_060A4CF4 = 4;
    }
}
