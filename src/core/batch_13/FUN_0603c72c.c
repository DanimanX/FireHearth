/* ROM 0x0603C72C */
// @func 0x0603C72C DECOMPILED
#include "sh2.h"

#define G_060BFC33 (*(volatile u8 *)0x060BFC33)
#define G_060A4D0D (*(volatile u8 *)0x060A4D0D)
#define G_060A4D02 (*(volatile u16 *)0x060A4D02)
#define G_25A00483 (*(volatile u8 *)0x25A00483)

/* Mode latch: when argument 1 is non-zero, pick 0/0 or 0x80/1 depending on
 * the word at 0x060A4D02 being 3. The byte at 0x060BFC33 is then mirrored to
 * 0x25A00483 (outside main RAM, meaning unknown). */
void FUN_0603c72c(u32 flag)
{
    if (flag) {
        if (G_060A4D02 == 3) {
            G_060BFC33 = 0;
            G_060A4D0D = 0;
        } else {
            G_060BFC33 = 0x80;
            G_060A4D0D = 1;
        }
    }
    G_25A00483 = G_060BFC33;
}
