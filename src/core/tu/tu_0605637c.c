/* Translation unit tu_0605637c (0x0605637C..0x06056528, 428 bytes)
 *
 * Hitachi SHC runtime / C library helpers (strlen, strncmp, bit-field insert,
 * word-loop strcmp, and strcpy):
 *   - FUN_0605637c  (16B): MATCHING   (16 bytes byte-identical under SHC 5.0r32)
 *   - FUN_0605638c  (62B): DECOMPILED (strncmp; SHC 5.0r32 keeps b in r5 and i
 *                          in r7, avoiding retail SHC 3.x's mov r5,r7)
 *   - FUN_060563cc (104B): DECOMPILED (hand-written SHC bit-field insert helper;
 *                          custom ABI in r0/r1/r2)
 *   - FUN_06056438 (114B): DECOMPILED (hand-written SHC strcmp word-loop helper;
 *                          custom ABI in r0/r1)
 *   - FUN_060564ac  (74B): DECOMPILED (hand-written SHC strcpy)
 */
#include "sh2.h"

extern u8 *FUN_06056740(u8 *dst, u8 *src);

/* ROM 0x0605637C */
// @func 0x0605637C MATCHING
u32 FUN_0605637c(const u8 *s)
{
    u32 n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}

/* ROM 0x0605638C */
// @func 0x0605638C DECOMPILED
s32 FUN_0605638c(const u8 *a, const u8 *b, u32 n)
{
    u32 i;

    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (*a++ != *b++ || *(a - 1) == 0) {
            break;
        }
    }
    return (s32)*(a - 1) - (s32)*(b - 1);
}

/* ROM 0x060563CC */
// @func 0x060563CC DECOMPILED
/* Hand-written SHC runtime bit-field insert helper (custom ABI: r0=value,
 * r1=field desc, r2=dst pointer). */
u32 FUN_060563cc(u32 value, u32 counts, volatile u32 *dst)
{
    s32 a = (s32)(counts & 0xFFu);
    s32 b = (s32)((counts >> 8) & 0xFFu);
    s32 cnt;
    s32 n;
    u32 field;
    u32 mask;
    u32 r0;

    field = 0;
    mask = 0xFFFFFFFFu;
    cnt = a;
    do {
        field = (field << 1) + 1;
        mask <<= 1;
        cnt--;
    } while (cnt > 0);
    r0 = value & field;
    field = r0;
    n = 32 - a - b;
    if (n != 0) {
        do {
            mask = (mask << 1) + 1;
            field <<= 1;
            n--;
        } while (n > 0);
    }
    *dst = (*dst & mask) | field;
    return r0;
}

/* ROM 0x06056438 */
// @func 0x06056438 DECOMPILED
/* Hand-written SHC runtime 4-bytes-at-a-time strcmp helper (custom ABI:
 * pointers arrive in r0 and r1). */
s32 FUN_06056438(const u8 *a, const u8 *b)
{
    const u8 *pa = a;
    const u8 *pb = b;
    u32 wa;
    u32 wb;

    for (;;) {
        wa = *(const u32 *)pa;
        wb = *(const u32 *)pb;
        if (((wb - 0x01010101u) & ~wb & 0x80808080u) != 0) {
            break;
        }
        if (wa != wb) {
            return (s32)(wa - wb);
        }
        pa += 4;
        pb += 4;
    }

    for (;;) {
        u8 ca = *pa++;
        u8 cb = *pb++;

        if (cb == 0 || ca != cb) {
            return (s32)ca - (s32)cb;
        }
    }
}

/* ROM 0x060564AC */
// @func 0x060564AC DECOMPILED
/* Hand-written SHC runtime strcpy (dispatches word-aligned copies to
 * FUN_06056740). */
u8 *FUN_060564ac(u8 *dst, u8 *src)
{
    u8 *out;
    u8 byte;

    if ((((u32)dst | (u32)src) & 3u) != 0) {
        out = dst;

        for (;;) {
            byte = *src++;
            *out++ = byte;
            if (byte == 0) {
                break;
            }

            byte = *src++;
            *out++ = byte;
            if (byte == 0) {
                break;
            }

            byte = *src++;
            *out++ = byte;
            if (byte == 0) {
                break;
            }

            byte = *src++;
            *out++ = byte;
            if (byte == 0) {
                break;
            }
        }

        return dst;
    }

    return FUN_06056740(dst, src);
}
