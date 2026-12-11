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
    struct {
        s16 state;
        s16 flags;
        s16 delay;
        s16 timer;
        s32 start;
        s32 end;
    } *st;
    s16 state;
    s32 i;
    s32 start;
    s32 end;
    s16 changed;
    s16 cr, cg, cb;
    s16 tr, tg, tb;

    st = (void *)0x060908A8;
    state = st->state;

    if ((s16)(state & 0x00FF) == 0) {
        if (state == 0x0100) {
            st->state = 0;
        }
        return;
    }

    if (state == 0x0301 || state == 0x0501) {
        st->state = (s16)(st->state & 0xFEFF);
    }

    if (st->timer++ < st->delay) {
        return;
    }
    st->timer = 0;

    start = st->start << 4;
    end = (st->end << 4) + 16;
    changed = 0;

    for (i = start; i < end; i++) {
        if ((G_0608F0A8[i] & 0x7FFF) == (G_0608F8A8[i] & 0x7FFF)) {
            continue;
        }
        if ((G_0608F8A8[i] & 0x8000) != 0) {
            continue;
        }

        tr = (s16)(G_0608F8A8[i] & 0x001F);
        tg = (s16)((G_0608F8A8[i] & 0x03E0) >> 5);
        tb = (s16)((G_0608F8A8[i] & 0x7C00) >> 10);

        cr = (s16)(G_0608F0A8[i] & 0x001F);
        cg = (s16)((G_0608F0A8[i] & 0x03E0) >> 5);
        cb = (s16)((G_0608F0A8[i] & 0x7C00) >> 10);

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
        st->state = 1;
    } else if ((st->flags & 1) == 1) {
        FUN_060070cc(st->start, st->end);
        if ((st->state & 0xFBFF) != 0) {
            st->state = 0x0301;
        } else {
            st->state = 0x0501;
        }
    } else {
        st->state = 0x0100;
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

    for (p = G_0608F0A8; p < G_0608F0A8 + 1024; ) {
        *p++ = 0;
        *p++ = 0;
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
    u16 *dst;

    if (count == 0x0100U) {
        start_idx &= 0x0300U;
    }

    dst = G_0608F0A8 + start_idx;

    while (count-- != 0) {
        if ((*src & 0x8000U) == 0) {
            if (G_060908BC != 0) {
                if (*dst != 0x7FFFU && *dst != *src) {
                    FUN_06042e00(0x060A7528U);
                    FUN_06042e00(0x060A754CU, (u32)*dst, (u32)*src, start_idx);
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
    return G_0608F0A8 + idx;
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
    volatile struct {
        u16 r0;
        u16 r2;
        u16 r4;
        u16 r6;
        u16 r8;
        u16 ra;
        u16 rc;
    } *reg;

    G_060908B8 = mode;
    if (mode == 0) {
        FUN_060ad0d8(6, 0);
        FUN_060ad1c8(0x0100, 0);
        FUN_060ad1c8(0x0200, 8);
        FUN_060ad1c8(0x0400, 16);
        FUN_060ad1c8(0x0800, 24);
    } else {
        u16 v;
        reg = (volatile void *)0x060C3528;
        G_060C3568 |= 0x80;
        v = reg->rc;
        reg->rc = (u16)((v & 0xFEFF) | 0x0100);
        G_060C3568 |= 0x80;
        v = reg->rc;
        reg->rc = (u16)((v & 0xFFBF) | 0x0040);
        G_060C3568 |= 0x80;
        v = reg->r0;
        reg->r0 = (u16)((v & 0x0FFF) | 0x3000);
    }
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
