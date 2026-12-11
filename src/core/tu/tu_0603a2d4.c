/* Translation unit tu_0603a2d4 (0x0603A2D4..0x0603A54C, 632 bytes) */
#include "sh2.h"

extern u32 FUN_06006648(u32 size);
extern u32 FUN_06007ba2(u32 i);
extern void FUN_06007ac8(s32 offset, s32 count, u16 *pal);

/* @func 0x0603A2D4 DECOMPILED */
void FUN_0603a2d4(void)
{
    s16 *src;
    u16 *copy;
    u16 *dst;
    s32 n;
    s16 val;
    s32 r;
    s32 g;
    s32 b;
    s32 sign;

    src = (s16 *)FUN_06007ba2(0);
    copy = (u16 *)0x060A4D66;
    dst = (u16 *)0x060A5566;
    n = 1024;
    do {
        val = *src++;
        *copy++ = (u16)val;
        r = (val >> 1) & 15;
        g = (val >> 6) & 15;
        b = (val >> 11) & 15;
        sign = (val < 0) ? 0x8000 : 0;
        *dst++ = (u16)(sign | (b << 10) | (g << 5) | r);

        val = *src++;
        *copy++ = (u16)val;
        r = (val >> 1) & 15;
        g = (val >> 6) & 15;
        b = (val >> 11) & 15;
        sign = (val < 0) ? 0x8000 : 0;
        *dst++ = (u16)(sign | (b << 10) | (g << 5) | r);

        val = *src++;
        *copy++ = (u16)val;
        r = (val >> 1) & 15;
        g = (val >> 6) & 15;
        b = (val >> 11) & 15;
        sign = (val < 0) ? 0x8000 : 0;
        *dst++ = (u16)(sign | (b << 10) | (g << 5) | r);

        val = *src++;
        *copy++ = (u16)val;
        r = (val >> 1) & 15;
        g = (val >> 6) & 15;
        b = (val >> 11) & 15;
        sign = (val < 0) ? 0x8000 : 0;
        *dst++ = (u16)(sign | (b << 10) | (g << 5) | r);

        n -= 4;
    } while (n != 0);

    FUN_06007ac8(0, 1024, (u16 *)0x060A5566);
}

/* Unlisted retail gap helper at 0x0603A4DE */
void FUN_0603a4de(void)
{
    FUN_06007ac8(0, 1024, (u16 *)0x060A4D66);
}

/* @func 0x0603A4E8 DECOMPILED */
void FUN_0603a4e8(void)
{
    u32 dst;
    u16 *src;
    u16 *d;
    u16 *s;
    u32 n;

    dst = FUN_06006648(0xC0);
    src = (u16 *)FUN_06007ba2(0x3A0);
    *(u32 *)0x060A5D68 = dst;

    d = (u16 *)dst;
    s = src;
    n = 96;
    do {
        *d++ = *s++;
        *d++ = *s++;
        n -= 3;
        *d++ = *s++;
    } while (n != 0);
}
