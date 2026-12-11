/* Translation unit tu_060bf980 (0x060BF980..0x060D0000) */
#include "sh2.h"

/* @func 0x060BF980 DECOMPILED */
void FUN_060bf980(u32 *p, u32 *out_b, u32 *out_c, u32 *out_d, u32 *out_a)
{
    u32 outer = *p;
    u8 *base = *(u8 **)(outer + 0x140);
    u8 *sub = (u8 *)(outer + 52);
    u32 computed;
    u32 diff;
    u32 result;

    computed = (*(u32 *)(sub + 0x80) << 12) + *(u32 *)(sub + 0x90);

    if (base[38] == 8) {
        diff = *(u32 *)(sub + 0x88) - computed;
    } else {
        diff = (*(u32 *)(sub + 0x88) - computed) << 1;
    }

    result = *(u32 *)(sub + 112) - diff;
    *out_a = result;

    if (result == 0) {
        *out_d = 0;
        *out_b = 0;
        *out_c = 0;
    } else {
        u32 val;

        if (*out_a + *(u32 *)(sub + 120) > *(u32 *)(sub + 116)) {
            val = *(u32 *)(sub + 116) - *(u32 *)(sub + 120);
        } else {
            val = *out_a;
        }

        *out_d = val;
        *out_b = *(u32 *)(sub + 120);
        *out_c = ((*(u32 *)(sub + 112) >> 1) << 1) + *(u32 *)(sub + 120);
    }
}

/* @func 0x060BFA18 DECOMPILED */
/* Position update: `q = *(u32 *)p + 52` selects the sub-object (the
 * `add #52,r4` sits in the `bf/s` delay slot, so it runs on both paths) and
 * `*(u32 *)(outer + 0x140)` gives the mode record (`mov.w 0x60bfa30` = 0x140).
 *
 * The 38th byte of that record decides the increment: byte 8 of mode means the
 * full value is added to the offset at q+0x88, any other value half of it
 * (32-bit `shlr`). The q+0x78 position always advances by arg & ~1 (the
 * `shlr`/`shll` pair). When it reaches the limit at q+0x74 it wraps by
 * subtracting q+0x70 with bit 0 cleared. `mov.w 0x60bfa76` = 0x88. */
void FUN_060bfa18(u32 *p, u32 v)
{
    u32 outer = *p;
    u8 *mode = *(u8 **)(outer + 0x140);
    u8 *q = (u8 *)(outer + 52);
    u32 half;

    if (mode[38] == 8)
        half = v;
    else
        half = v >> 1;

    *(u32 *)(q + 0x88) += half;
    *(u32 *)(q + 0x78) += v & ~1U;

    if (*(u32 *)(q + 0x78) >= *(u32 *)(q + 0x74))
        *(u32 *)(q + 0x78) -= (*(u32 *)(q + 0x70) >> 1) << 1;
}

/* @func 0x060BFA78 DECOMPILED */
/* Backward word fill. The end pointer is `p + n` words and the countdown is
 * signed (`cmp/pz`), so a zero count fills nothing:
 *   end = (u16 *)((u8 *)p + n * 2);  while (--n >= 0) *--end = value;
 * The decrement sits at the loop head and the store is the `bt` target, which
 * is why the entry point branches into the middle of the loop. */
void FUN_060bfa78(u16 *p, u16 value, s32 n)
{
    p += n;

    while (--n >= 0)
        *--p = value;
}

/* @func 0x060BFAA4 DECOMPILED */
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

/* @func 0x060bfabe DECOMPILED */
/*
 * memmove(dest, src, count)
 *
 * Copies count bytes from src to dest.  When dest lies above src the copy
 * runs top-down so an overlapping source is not destroyed before it is read;
 * when dest is at or below src the copy runs bottom-up.  Identical pointers
 * copy nothing.
 */
void FUN_060bfabe(u8 *dest, u8 *src, s32 count)
{
    if (dest < src) {
        while (--count >= 0) {
            *dest++ = *src++;
        }
    } else if (dest > src) {
        dest += count;
        src += count;
        while (--count >= 0) {
            *--dest = *--src;
        }
    }
}

/* @func 0x060BFAF2 DECOMPILED */
/* Copies count words from src to dst, forward or backward depending on ordering. */
void FUN_060bfaf2(u32 *dst, u32 *src, s32 count)
{
    if (dst < src) {
        while (--count >= 0) {
            *dst++ = *src++;
        }
    } else if (dst > src) {
        dst += count;
        src += count;
        while (--count >= 0) {
            *--dst = *--src;
        }
    }
}

/* @func 0x060BFB2A DECOMPILED */
void FUN_060bfb2a(u8 *tmp, u8 *buf, s32 total, s32 count)
{
    s32 rem = total - count;

    FUN_060bfabe(tmp, buf, count);
    FUN_060bfabe(buf, buf + count, rem);
    FUN_060bfabe(buf + rem, tmp, count);
}

/* @func 0x060BFB68 DECOMPILED */
void FUN_060bfb68(u32 *tmp, u32 *buf, s32 total, s32 count)
{
    s32 rem = total - count;

    FUN_060bfaf2(tmp, buf, count);
    FUN_060bfaf2(buf, buf + count, rem);
    FUN_060bfaf2(buf + rem, tmp, count);
}
