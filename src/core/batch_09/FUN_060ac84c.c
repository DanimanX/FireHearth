/* ROM 0x060AC84C */
// @func 0x060AC84C DECOMPILED
#include "sh2.h"

/* Block copy of `n` *bytes* done as n/2 halfwords: the count is halved with
 * `shlr r6`, so a trailing odd byte is silently dropped.  The source pointer
 * is advanced in the delay slot of the loop branch. */
void FUN_060ac84c(u16 *dst, const u16 *src, u32 n)
{
    u32 i;
    u32 cnt = n >> 1;

    if (cnt == 0)
        return;
    i = 0;
    do {
        i++;
        *dst++ = *src++;
    } while (i < cnt);
}
