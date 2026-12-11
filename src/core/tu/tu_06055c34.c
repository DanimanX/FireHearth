/* Translation unit tu_06055c34 (0x06055C34..0x06055DB0, 380 bytes)
 *
 * Hand-written Hitachi SHC runtime helpers (non-standard r0/r1/r2 ABI):
 *   - FUN_06055c34: 4-byte-aligned block copy (jump-table unrolled up to 64B)
 *   - FUN_06055cf4: unaligned byte copy (4x unrolled)
 *   - FUN_06055d2c: strcmp with 4-byte aligned fast-path to FUN_06056438
 */
#include "sh2.h"

extern s32 FUN_06056438(const s8 *s1, const s8 *s2);

/* ROM 0x06055C34 */
// @func 0x06055C34 DECOMPILED
void FUN_06055c34(u32 count, u32 *dst, const u32 *src)
{
    if (count <= 64u) {
        switch (count >> 2) {
        case 16: dst[15] = src[15]; /* fall through */
        case 15: dst[14] = src[14]; /* fall through */
        case 14: dst[13] = src[13]; /* fall through */
        case 13: dst[12] = src[12]; /* fall through */
        case 12: dst[11] = src[11]; /* fall through */
        case 11: dst[10] = src[10]; /* fall through */
        case 10: dst[9]  = src[9];  /* fall through */
        case 9:  dst[8]  = src[8];  /* fall through */
        case 8:  dst[7]  = src[7];  /* fall through */
        case 7:  dst[6]  = src[6];  /* fall through */
        case 6:  dst[5]  = src[5];  /* fall through */
        case 5:  dst[4]  = src[4];  /* fall through */
        case 4:  dst[3]  = src[3];  /* fall through */
        case 3:  dst[2]  = src[2];  /* fall through */
        case 2:  dst[1]  = src[1];  /* fall through */
        case 1:  dst[0]  = src[0];  /* fall through */
        case 0:
        default:
            return;
        }
    }

    while (count >= 4u) {
        *dst++ = *src++;
        count -= 4u;
    }
}

/* ROM 0x06055CF4 */
// @func 0x06055CF4 DECOMPILED
void FUN_06055cf4(u32 count, u8 *dst, const u8 *src)
{
    u32 end;

    if (count == 0u)
        return;

    end = (u32)src + count;
    for (;;) {
        *dst = *src++;
        if (!((u32)end > (u32)src))
            break;
        dst[1] = *src++;
        if (!((u32)end > (u32)src))
            break;
        dst[2] = *src++;
        if (!((u32)end > (u32)src))
            break;
        dst[3] = *src++;
        dst += 4;
        if (!((u32)end > (u32)src))
            break;
    }
}

/* ROM 0x06055D2C */
// @func 0x06055D2C DECOMPILED
s32 FUN_06055d2c(const s8 *s1, const s8 *s2)
{
    s32 c1;
    s32 c2;

    if ((((u32)s1 & 3u) | ((u32)s2 & 3u)) != 0u) {
        for (;;) {
            c1 = *s1++;
            c2 = *s2++;
            if (c1 != c2 || c1 == 0)
                return c1 - c2;
            c1 = *s1++;
            c2 = *s2++;
            if (c1 != c2 || c1 == 0)
                return c1 - c2;
            c1 = *s1++;
            c2 = *s2++;
            if (c1 != c2 || c1 == 0)
                return c1 - c2;
            c1 = *s1++;
            c2 = *s2++;
            if (c1 != c2 || c1 == 0)
                return c1 - c2;
        }
    }

    return FUN_06056438(s1, s2);
}
