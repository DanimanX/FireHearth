/* ROM 0x060BFAA4 */
// @func 0x060BFAA4 DECOMPILED
#include "sh2.h"

/* Descending copy of n longs: both pointers are biased by n first, then each
 * iteration pre-decrements source and destination and copies one long, looping
 * while the decremented counter has not gone negative (`add #-1` / `cmp/pz` /
 * `bt`). */
void FUN_060bfaa4(u32 *dst, u32 *src, s32 n)
{
    dst += n;
    src += n;

    while (--n >= 0)
        *--dst = *--src;
}
