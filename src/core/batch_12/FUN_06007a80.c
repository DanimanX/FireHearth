/* ROM 0x06007A80 */
// @func 0x06007A80 DECOMPILED
#include "sh2.h"

/* Fills words [start << 4, end << 4) of the table at 0x0608F0A8 with `val`
 * and then raises the "table dirty" word at 0x0608F0A4.
 * The addressing in the ROM is: word pointer = 0x0608F0A8 + (start << 5),
 * loop counter = start << 4 .. end << 4 stepping 2 bytes per iteration, i.e.
 * every unit of `start`/`end` covers 32 bytes (16 words).  That is the
 * shape the original compiler produced; it is preserved here verbatim.
 * The loop bounds are compared with cmp/ge (a signed compare), so the two
 * bounds are written as s32 rather than u32. */
void FUN_06007a80(s32 start, s32 end, u16 val)
{
    volatile u16 *p = (volatile u16 *)(0x0608F0A8 + (start << 5));
    s32 i;

    for (i = start << 4; i < (end << 4); i++)
        *p++ = val;

    *(volatile u16 *)0x0608F0A4 = 1;
}
