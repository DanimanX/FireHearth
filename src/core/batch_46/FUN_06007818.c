/* ROM 0x06007818 */
// @func 0x06007818 DECOMPILED
#include "sh2.h"

extern void FUN_060070cc(s32 start_bank, s32 end_bank);

#define G_0608F0A4 (*(volatile u16 *)0x0608F0A4)
#define G_0608F0A6 (*(volatile u16 *)0x0608F0A6)
#define G_0608F0A8 ((volatile u16 *)0x0608F0A8)
#define G_0608F8A8 ((volatile u16 *)0x0608F8A8)
#define G_060908A8 ((volatile u8 *)0x060908A8)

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

    st = G_060908A8;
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
