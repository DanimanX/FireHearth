/* ROM 0x06007AC8 */
// @func 0x06007AC8 DECOMPILED
#include "sh2.h"

#define TBL_0608F0A8 0x0608F0A8u
#define G_0608F0A6   (*(volatile u16 *)0x0608F0A6)

/* Word copy into the fixed buffer at 0x0608F0A8: destination is
 * buffer + index*2, `count` words are copied from arg 3, then the "table
 * written" latch 0x0608F0A6 is set. Both pointers post-increment by 2. */
void FUN_06007ac8(u32 index, s32 count, const u16 *src)
{
    volatile u16 *dst = (volatile u16 *)(TBL_0608F0A8 + index * 2);

    while (count-- != 0)
        *dst++ = *src++;

    G_0608F0A6 = 1;
}
