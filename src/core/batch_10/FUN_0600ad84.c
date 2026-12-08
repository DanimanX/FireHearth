/* ROM 0x0600AD84 */
// @func 0x0600AD84 DECOMPILED
#include "sh2.h"

#define TBL_06090902 0x06090902u

/* Index is scaled by 10 (shll2/add/shll), i.e. 10-byte records starting at
 * the (2-byte aligned) base 0x06090902. Returns bits 15..8 of the record's
 * first word divided by 32 (`and 0xFF00` then five single-bit `shar`s; the
 * result is the same as `and 0x7F8` after a plain >>5). */
s32 FUN_0600ad84(u32 index)
{
    u16 w = *(volatile u16 *)(TBL_06090902 + (u16)(index * 10));

    return (s32)((w & 0xFF00u) >> 5);
}
