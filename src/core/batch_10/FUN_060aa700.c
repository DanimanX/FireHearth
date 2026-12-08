/* ROM 0x060AA700 */
// @func 0x060AA700 DECOMPILED
#include "sh2.h"

#define G_060C0CF4 (*(volatile u32 *)0x060C0CF4)
#define G_060C0D00 (*(volatile u8  *)0x060C0D00)
/* 0x20100061 is the SMPC IREG window; the same constant also appears as the
 * 32-bit threshold the frame cell is compared against. */
#define SMPC_IREG_20100061 0x20100061u

/* When the counter cell 0x060C0CF4 has reached 0x20100061 and bit 5 of the
 * SMPC interrupt register at 0x20100061 is set, arm state 2 in 0x060C0D00. */
void FUN_060aa700(void)
{
    if (G_060C0CF4 >= SMPC_IREG_20100061) {
        if ((*(volatile u8 *)SMPC_IREG_20100061 & 0x20) == 0x20)
            G_060C0D00 = 2;
    }
}
