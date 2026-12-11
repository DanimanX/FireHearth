/* Translation unit tu_06007818 (0x06007818..0x06007CCC, 1204 bytes)
 *
 * Palette fade step, palette fill/clear/copy/update, palette dirty-flag
 * and DMA flush helpers, display-mode switch, and unlisted gap helpers
 * at 0x06007AA6, 0x06007C9C, 0x06007CA4, 0x06007CAC.
 */
#include "sh2.h"

extern void FUN_060070cc(s32 start_bank, s32 end_bank);
extern void FUN_06042e00(u32 fmt, ...);
extern void FUN_06042e04(void);
extern void FUN_060a9b60(u32 dst, u32 src, u32 len);
extern void FUN_060ad0d8(u32 a, u32 b);
extern void FUN_060ad1c8(u32 a, u32 b);

#define G_0608F0A4 (*(u16 *)0x0608F0A4)
#define G_0608F0A6 (*(u16 *)0x0608F0A6)
#define G_0608F0A8 ((u16 *)0x0608F0A8)
#define G_0608F8A8 ((u16 *)0x0608F8A8)
#define G_060908A8 ((u8 *)0x060908A8)
#define G_060908B8 (*(u32 *)0x060908B8)
#define G_060908BC (*(s8 *)0x060908BC)
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3528 (*(volatile u16 *)0x060C3528)
#define G_060C3534 (*(volatile u16 *)(0x060C3528 + 12))

/* ROM 0x06007818 */
// @func 0x06007818 DECOMPILED
void FUN_06007818(void)
{
    volatile u8 *st;
    u16 state;
    s16 timer;
    s32 i;
    s32 start;
    s32 end;
    s16 changed;
    u16 cur;
    u16 tgt;
    s16 cr, cg, cb;
    s16 tr, tg, tb;

    st = (volatile u8 *)0x060908A8;
    state = *(volatile u16 *)(st + 0);

    if ((state & 0x00FF) == 0) {
        if (state == 0x0100) {
            *(volatile u16 *)(st + 0) = 0;
        }
        return;
    }

    if (state == 0x0301 || state == 0x0501) {
        *(volatile u16 *)(st + 0) = (u16)(*(volatile u16 *)(st + 0) & 0xFEFF);
    }

    timer = *(volatile s16 *)(st + 6);
    *(volatile s16 *)(st + 6) = (s16)(timer + 1);
    if (timer < *(volatile s16 *)(st + 4)) {
        return;
    }
    *(volatile s16 *)(st + 6) = 0;

    start = *(volatile s32 *)(st + 8) << 4;
    end = (*(volatile s32 *)(st + 12) << 4) + 16;
    changed = 0;

    for (i = start; i < end; i++) {
        cur = G_0608F0A8[i];
        tgt = G_0608F8A8[i];

        if ((cur & 0x7FFF) == (tgt & 0x7FFF)) {
            continue;
        }
        if ((tgt & 0x8000) != 0) {
            continue;
        }

        tr = (s16)(tgt & 0x001F);
        tg = (s16)((tgt & 0x03E0) >> 5);
        tb = (s16)((tgt & 0x7C00) >> 10);

        cr = (s16)(cur & 0x001F);
        cg = (s16)((cur & 0x03E0) >> 5);
        cb = (s16)((cur & 0x7C00) >> 10);

        if (tr > cr) {
            cr = (s16)(cr + 1);
            if (cr >= tr) {
                cr = tr;
            }
        } else if (tr < cr) {
            cr = (s16)(cr - 1);
            if (cr <= tr) {
                cr = tr;
            }
        }

        if (tg > cg) {
            cg = (s16)(cg + 1);
            if (cg >= tg) {
                cg = tg;
            }
        } else if (tg < cg) {
            cg = (s16)(cg - 1);
            if (cg <= tg) {
                cg = tg;
            }
        }

        if (tb > cb) {
            cb = (s16)(cb + 1);
            if (cb >= tb) {
                cb = tb;
            }
        } else if (tb < cb) {
            cb = (s16)(cb - 1);
            if (cb <= tb) {
                cb = tb;
            }
        }

        G_0608F0A8[i] = (u16)((G_0608F0A8[i] & 0x8000) | (cb << 10) | (cg << 5) | cr);
        changed = 1;
    }

    if (changed != 0) {
        G_0608F0A4 = 1;
        G_0608F0A6 = 1;
        *(volatile u16 *)(st + 0) = 1;
    } else if ((*(volatile u16 *)(st + 2) & 1) == 1) {
        FUN_060070cc(*(volatile s32 *)(st + 8), *(volatile s32 *)(st + 12));
        if ((*(volatile u16 *)(st + 0) & 0xFBFF) != 0) {
            *(volatile u16 *)(st + 0) = 0x0301;
        } else {
            *(volatile u16 *)(st + 0) = 0x0501;
        }
    } else {
        *(volatile u16 *)(st + 0) = 0x0100;
    }
}

/* ROM 0x06007A80 */
// @func 0x06007A80 DECOMPILED
void FUN_06007a80(s32 start, s32 end, u16 val)
{
    s32 i;

    start <<= 4;
    end <<= 4;
    for (i = start; i < end; i++) {
        G_0608F0A8[i] = val;
    }
    G_0608F0A4 = 1;
}

/* ROM 0x06007AA6 (unlisted helper in symbols.txt) */
void FUN_06007aa6(void)
{
    u16 *p;

    for (p = G_0608F0A8; p < G_0608F0A8 + 1024; p++) {
        *p = 0;
    }
    G_0608F0A4 = 1;
}

/* ROM 0x06007AC8 */
// @func 0x06007AC8 DECOMPILED
void FUN_06007ac8(s32 off, s32 count, u16 *src)
{
    u16 *s = src;
    u16 *dst = G_0608F0A8 + off;

    while (count-- != 0) {
        *dst++ = *s++;
    }
    *(volatile u16 *)0x0608F0A6 = 1;
}

/* ROM 0x06007AE8 */
// @func 0x06007AE8 DECOMPILED
void FUN_06007ae8(u32 start_idx, u32 count, u16 *src)
{
    volatile u16 *dst;
    u16 val;
    u16 cur;

    if (count == 0x0100U) {
        start_idx &= 0x0300U;
    }

    dst = (volatile u16 *)0x0608F0A8 + start_idx;

    while (count-- != 0) {
        val = *src;
        if ((val & 0x8000U) == 0) {
            if (*(volatile s8 *)0x060908BC != 0) {
                cur = *dst;
                if (cur != 0x7FFFU && cur != val) {
                    FUN_06042e00(0x060A7528U);
                    FUN_06042e00(0x060A754CU, (u32)cur, (u32)val, start_idx);
                    FUN_06042e04();
                }
            }

            if (start_idx < 0x0200U) {
                *dst = (u16)((*dst & 0x8000U) | *src);
            } else {
                *dst = *src;
            }
        }

        dst++;
        src++;
        start_idx++;
    }

    *(volatile u16 *)0x0608F0A6 = 1;
}

/* ROM 0x06007BA2 */
// @func 0x06007BA2 DECOMPILED
u16 *FUN_06007ba2(s32 idx)
{
    u32 a = (u32)idx << 1;

    return (u16 *)(a + 0x0608F0A8U);
}

/* ROM 0x06007BAC */
// @func 0x06007BAC DECOMPILED
void FUN_06007bac(void)
{
    *(volatile u16 *)0x0608F0A6 = 1;
}

/* ROM 0x06007BB4 */
// @func 0x06007BB4 DECOMPILED
s16 FUN_06007bb4(s16 val)
{
    s16 old = (s16)G_0608F0A4;

    G_0608F0A4 = (u16)val;
    return old;
}

/* ROM 0x06007BBC */
// @func 0x06007BBC DECOMPILED
void FUN_06007bbc(void)
{
    if (G_0608F0A4 && G_0608F0A6) {
        FUN_060a9b60(0x25F00000U, (u32)G_0608F0A8, 0x0800U);
        G_0608F0A6 = 0;
    }
}

/* ROM 0x06007BE6 */
// @func 0x06007BE6 DECOMPILED
void FUN_06007be6(u32 mode)
{
    u16 v;

    G_060908B8 = mode;
    if (mode == 0) {
        FUN_060ad0d8(6, 0);
        FUN_060ad1c8(0x0100, 0);
        FUN_060ad1c8(0x0200, 8);
        FUN_060ad1c8(0x0400, 16);
        FUN_060ad1c8(0x0800, 24);
        return;
    }
    G_060C3568 |= 0x80;
    v = G_060C3534;
    G_060C3534 = (u16)((v & 0xFEFF) | 0x0100);
    G_060C3568 |= 0x80;
    v = G_060C3534;
    G_060C3534 = (u16)((v & 0xFFBF) | 0x0040);
    G_060C3568 |= 0x80;
    v = G_060C3528;
    G_060C3528 = (u16)((v & 0x0FFF) | 0x3000);
}

/* ROM 0x06007C9C (unlisted helper in symbols.txt) */
void FUN_06007c9c(void)
{
    G_060908BC = 1;
}

/* ROM 0x06007CA4 (unlisted helper in symbols.txt) */
void FUN_06007ca4(void)
{
    G_060908BC = 0;
}

/* ROM 0x06007CAC (unlisted helper in symbols.txt) */
s8 FUN_06007cac(void)
{
    return G_060908BC;
}
