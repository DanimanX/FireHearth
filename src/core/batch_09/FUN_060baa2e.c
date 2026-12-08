/* ROM 0x060BAA2E */
// @func 0x060BAA2E DECOMPILED
#include "sh2.h"

/* Field-wise structure copy: two leading words verbatim, then four
 * single bytes that the original permutes (src+25 -> dst+10, src+9 -> dst+11,
 * src+10 -> dst+8, src+11 -> dst+9).  The permutation is hard evidence from
 * the offsets; the meaning of the bytes is unknown. */
void FUN_060baa2e(u8 *dst, const u8 *src)
{
    *(u32 *)(dst + 0)  = *(const u32 *)(src + 0);
    *(u32 *)(dst + 4)  = *(const u32 *)(src + 4);
    *(u8 *)(dst + 10)  = *(const u8 *)(src + 25);
    *(u8 *)(dst + 11)  = *(const u8 *)(src + 9);
    *(u8 *)(dst + 8)   = *(const u8 *)(src + 10);
    *(u8 *)(dst + 9)   = *(const u8 *)(src + 11);
}
