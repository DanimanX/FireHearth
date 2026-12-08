/* ROM 0x060B7B24 */
// @func 0x060B7B24 DECOMPILED
#include "sh2.h"

/* Copies five packed bytes from one record into another, spreading the last
 * four over dst+4..dst+7, and stores the 24-bit payload of src+4 (mask
 * 0x00FFFFFF) as a word at dst+8.  Field meanings are unknown. */
void FUN_060b7b24(const u8 *src, u8 *dst)
{
    dst[0] = src[0];
    dst[4] = src[1];
    dst[5] = src[2];
    dst[6] = src[3];
    dst[7] = src[4];
    *(u32 *)(dst + 8) = *(const u32 *)(src + 4) & 0x00FFFFFFu;
}
