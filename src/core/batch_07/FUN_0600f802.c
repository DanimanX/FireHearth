/* ROM 0x0600F802 */
// @func 0x0600F802 DECOMPILED
#include "sh2.h"

/* Searches the byte table at 0x06058160 for the value (a0 & 7) and returns
 * its index. There is no upper bound in the original - it relies on the key
 * being present - and `extu.b` re-materialises the masked key on every
 * iteration, so the table entry is compared as an unsigned byte. The table
 * base is loaded into a register once and indexed with `mov.b @(r0,r6)`. */
#define G_06058160 ((volatile u8 *)0x06058160)

s32 FUN_0600f802(u32 a0)
{
    const volatile u8 *table = G_06058160;   /* hoisted: cc1 2.7 crashes on
                                              * ((u8 *)CONST)[i] in a loop */
    u8 key = (u8)(a0 & 7);
    s32 i = 0;

    while (table[i] != key)
        i++;
    return i;
}
