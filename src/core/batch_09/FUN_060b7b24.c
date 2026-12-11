/* ROM 0x060B7B24 */
// @func 0x060B7B24 DECOMPILED
#include "sh2.h"

/* Copies five packed bytes from one record into another, spreading the last
 * four over dst+4..dst+7, and stores the 24-bit payload of src+4 (mask
 * 0x00FFFFFF) as a word at dst+8.  Field meanings are unknown. */
struct src_060b7b24 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    u32 e;
};

void FUN_060b7b24(const struct src_060b7b24 *src, u8 *dst)
{
    u32 e;

    dst[0] = src->a;
    dst[4] = src->b;
    dst[5] = src->c;
    dst[6] = src->d;
    dst[7] = *((const u8 *)src + 4);
    e = src->e;
    *(u32 *)(dst + 8) = e & 0x00FFFFFFu;
}
