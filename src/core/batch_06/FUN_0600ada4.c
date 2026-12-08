/* ROM 0x0600ADA4 */
// @func 0x0600ADA4 DECOMPILED
#include "sh2.h"

/* Table of 10-byte records based at 0x06090902 (work RAM).
 * The index is `a0 * 10` truncated to 16 bits (`extu.w r4,r4`), and the
 * returned word is masked with the pool word at 0x0600AE3A = 0x00FF. */
#define G_06090902_AT(i) (*(volatile u16 *)(0x06090902u + (u32)(i)))

u32 FUN_0600ada4(u32 a0)
{
    u32 off = (a0 * 10) & 0xFFFF;

    return 0x00FF & (u32)G_06090902_AT(off);
}
