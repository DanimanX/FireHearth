/* Translation unit tu_06055db0 (0x06055DB0..0x06056060, 688 bytes)
 *
 * Hitachi SHC runtime support library routines:
 *   - FUN_06055db0: dynamic left-shift helper (custom r0/r1 ABI)
 *   - FUN_06055e70: dynamic right-shift helper (custom r0/r1 ABI)
 *   - FUN_06055f68: abs()      — MATCHING under Hitachi SHC 5.0r32
 *   - FUN_06055f78: memmove()  — DECOMPILED (88% under Hitachi SHC 5.0r32)
 *   - FUN_06055fbc: memset()   — MATCHING under Hitachi SHC 5.0r32
 *   - FUN_06055fd4: double-to-int soft-float helper (stack ABI)
 */
#include "sh2.h"

/* ROM 0x06055DB0 */
// @func 0x06055DB0 DECOMPILED
u32 FUN_06055db0(u32 val, u32 shift)
{
    if ((s32)shift < 0 || shift >= 32u) {
        return 0;
    }
    return val << shift;
}

/* ROM 0x06055E70 */
// @func 0x06055E70 DECOMPILED
s32 FUN_06055e70(s32 val, u32 shift)
{
    if ((s32)shift < 0) {
        return 0;
    }
    if (shift >= 32u) {
        return (val < 0) ? -1 : 0;
    }
    return val >> shift;
}

/* ROM 0x06055F68 */
// @func 0x06055F68 MATCHING
s32 FUN_06055f68(s32 value)
{
    if (value > 0) {
        return value;
    }
    return -value;
}

/* ROM 0x06055F78 */
// @func 0x06055F78 DECOMPILED
u8 *FUN_06055f78(u8 *dst, u8 *src, u32 n)
{
    u32 i;

    if (dst != src) {
        i = 0;
        if (dst < src) {
            u8 *d = dst;
            u8 *s = src;
            while (i < n) {
                *d++ = *s++;
                i++;
            }
        } else {
            u8 *d = dst + n;
            u8 *s = src + n;
            while (i < n) {
                *--d = *--s;
                i++;
            }
        }
    }
    return dst;
}

/* ROM 0x06055FBC */
// @func 0x06055FBC MATCHING
u8 *FUN_06055fbc(u8 *p, u8 c, u32 n)
{
    u32 i = 0;
    u8 *q = p;

    while (i < n) {
        *q = c;
        i++;
        q++;
    }
    return p;
}

/* ROM 0x06055FD4 */
// @func 0x06055FD4 DECOMPILED
u32 FUN_06055fd4(u32 hi, u32 lo)
{
    s32 n;
    u32 m;

    n = (s32)((hi >> 20) & 0x7FFu) - 0x3FF;
    if (n < 0) {
        return 0;
    }
    if (n > 83) {
        return 0;
    }

    m = (hi & 0xFFFFFu) | 0x100000u;
    n -= 20;

    if (n < 0) {
        m >>= (u32)(-n);
    } else if (n < 32) {
        if (n != 0) {
            m = (m << (u32)n) | (lo >> (u32)(32 - n));
        }
    } else {
        m = lo << (u32)(n - 32);
    }

    if (hi & 0x80000000u) {
        m = 0u - m;
    }
    return m;
}
