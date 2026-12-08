/* ROM 0x06030FBE */
// @func 0x06030FBE DECOMPILED
#include "sh2.h"

extern void FUN_06030744(u32 a, u32 b);
extern void FUN_060307aa(u32 a, u32 b);
extern void FUN_060308a6(u32 a, u32 b);

/* Position/velocity words driven by the three helper calls, all in High Work
 * RAM.  0x060A49A0 is the accumulated position, 0x060A499C the step (with
 * 0x060A499E as its per-frame decrement), 0x060A48E4 the end of the range,
 * and 0x060A49A4 / 0x060A49A8 the two satellites updated along with it. */
#define W_060A49A0 (*(u16 *)0x060A49A0)
#define W_060A499C (*(u16 *)0x060A499C)
#define W_060A499E (*(u16 *)0x060A499E)
#define W_060A48E4 (*(u16 *)0x060A48E4)
#define W_060A49A4 (*(u16 *)0x060A49A4)
#define W_060A49A8 (*(u16 *)0x060A49A8)
#define W_060A49A2 (*(u16 *)0x060A49A2)
#define W_060A49A6 (*(u16 *)0x060A49A6)
#define W_060A49AA (*(u16 *)0x060A49AA)

/* Advances a 16-bit scroll position until it reaches the limit word.  Once
 * the position is >= 0x060A48E4 the routine reports 1 (r13 = r5 = 1) and
 * only refreshes the three outputs.  Otherwise the step is decremented,
 * clamped to at least 1 (`cmp/pl` + store of 1), applied to the position and
 * to 0x060A49A4, and subtracted from 0x060A49A8, after which the three
 * helpers are called with the matching offsets.  All loads are `mov.w`
 * (sign-extended) and stores `mov.w` (low half). */
s32 FUN_06030fbe(void)
{
    s32 ret = 0;

    if ((s16)W_060A49A0 < (s16)W_060A48E4) {
        s32 step;

        W_060A499C = (u16)((s16)W_060A499C - (s16)W_060A499E);
        if ((s16)W_060A499C <= 0)
            W_060A499C = 1;
        step = (s16)W_060A499C;
        W_060A49A0 = (u16)((s16)W_060A49A0 + step);
        W_060A49A4 = (u16)((s16)W_060A49A4 + step);
        W_060A49A8 = (u16)((s16)W_060A49A8 - step);
    } else {
        ret = 1;
    }
    FUN_06030744((u32)(s16)W_060A49A0, (u32)(s16)W_060A49A2);
    FUN_060307aa((u32)(s16)W_060A49A4, (u32)(s16)W_060A49A6);
    FUN_060308a6((u32)(s16)W_060A49A8, (u32)(s16)W_060A49AA);
    return ret;
}
