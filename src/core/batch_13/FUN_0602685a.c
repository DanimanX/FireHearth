/* ROM 0x0602685A */
// @func 0x0602685A DECOMPILED
#include "sh2.h"

#define G_060A47A4 (*(volatile u32 *)0x060A47A4)
#define G_060A47D0 (*(volatile u32 *)0x060A47D0)
#define G_060A47D4 (*(volatile u32 *)0x060A47D4)

/* Clears one word, sets two words to -1 and zeroes 82 bytes of a table at
 * 0x060BFBDE two bytes per iteration. */
void FUN_0602685a(void)
{
    volatile u8 *p = (volatile u8 *)0x060BFBDE;
    s16 i = 0;

    G_060A47A4 = 0;
    G_060A47D0 = 0xFFFFFFFF;
    G_060A47D4 = 0xFFFFFFFF;
    do {
        *p++ = 0;
        i += 2;
        *p++ = 0;
    } while (i < 82);
}
