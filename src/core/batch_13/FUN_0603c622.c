/* ROM 0x0603C622 */
// @func 0x0603C622 DECOMPILED
#include "sh2.h"

#define G_060BFC49 (*(volatile u8 *)0x060BFC49)
#define G_060A4D02 (*(volatile u16 *)0x060A4D02)

/* Looks the mode word up in a 3-entry table of bytes (0, 5, 10) and stores
 * the result. No meaningful return value: r0 is only the switch scratch and
 * differs per path (0 / 5 / the mode word). */
void FUN_0603c622(void)
{
    switch (G_060A4D02) {
    case 0:
        G_060BFC49 = 0;
        break;
    case 1:
        G_060BFC49 = 5;
        break;
    case 2:
        G_060BFC49 = 10;
        break;
    }
}
