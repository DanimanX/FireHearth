/* Translation unit tu_06006fe0 (0x06006FE0..0x06007818) */
#include "sh2.h"

struct ctrl_060908a8 {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 f12;
};

/* @func 0x06006FE0 DECOMPILED */
void FUN_06006fe0(void)
{
    u16 *src = (u16 *)0x0608F0A8;
    u16 *dst = (u16 *)0x060900A8;
    u16 *msk = (u16 *)0x0608F8A8;
    struct ctrl_060908a8 *ctrl = (struct ctrl_060908a8 *)0x060908A8;
    s32 i;

    for (i = 0; i < 0x400; i++) {
        dst[i] = src[i];
    }

    for (i = 0; i < 0x400; i++) {
        msk[i] = (u16)(src[i] & 0x7FFF);
    }

    ctrl->f8 = 0;
    ctrl->f12 = 1;
    ctrl->f6 = 0;
    ctrl->f4 = 0;
    ctrl->f0 = 0;
    ctrl->f2 = 0;
}

/* @func 0x060070CC DECOMPILED */
void FUN_060070cc(s32 lo, s32 hi)
{
    s32 i = lo * 16;
    s32 end = hi * 16 + 16;

    while (i < end) {
        u16 x;
        u16 y;

        i++;
        x = ((u16 *)0x0608F8A8)[i];
        y = ((u16 *)0x060900A8)[i];
        ((u16 *)0x060900A8)[i] = (u16)((y & 0x7FFF) | (x & (u16)~0x7FFF));
        ((u16 *)0x0608F8A8)[i] = (u16)((x & 0x7FFF) | (y & (u16)~0x7FFF));
    }
}
