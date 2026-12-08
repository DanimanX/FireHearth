/* ROM 0x0601F784 */
// @func 0x0601F784 DECOMPILED
#include "sh2.h"

#define G_0608F0A6 (*(volatile u16 *)0x0608F0A6)

/* Copies the 16-byte record selected by argument 1 from the table at
 * 0x0605E6A0 (stride 0x10) to 0x0608F4C8 -- two words per iteration, with
 * the counter running 8, 6, ... 0 -- then raises the flag at 0x0608F0A6.
 * The table's contents are not known. */
void FUN_0601f784(u16 index)
{
    volatile u16 *src = (volatile u16 *)(0x0605E6A0 + index * 16);
    volatile u16 *dst = (volatile u16 *)0x0608F4C8;
    s32 n = 8;

    do {
        dst[0] = src[0];
        n -= 2;
        dst[1] = src[1];
        src += 2;
        dst += 2;
    } while (n != 0);
    G_0608F0A6 = 1;
}
