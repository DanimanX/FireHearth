/* ROM 0x060AED60 */
// @func 0x060AED60 DECOMPILED
#include "sh2.h"

extern void FUN_060b752c(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4);

#define G_060C54DA (*(volatile u16 *)0x060C54DA)
#define G_060C26DC (*(volatile u16 *)0x060C26DC)
#define G_060C3524 (*(volatile u16 *)0x060C3524)
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

/* Configures VDP2 window 0 or window 1 bounds at 0x060C26EC (doubling X
 * coordinates when display width 0x060C54DA <= 352), updates window control
 * bits via FUN_060b752c, and marks the dirty flag at 0x060C54D8. */
void FUN_060aed60(u8 win_id, u32 arg1, u32 arg2, u32 arg3, u16 x0, u16 y0, u16 x1, u16 y1)
{
    u32 base;
    volatile u16 *p0;
    volatile u16 *p1;
    u32 ctrl;
    s8 win_bit;
    s32 mask_a;
    s32 bit_b;
    s32 mask_b;

    base = 0x060C26ECUL;

    if (win_id == 0U) {
        *(volatile u32 *)(base + 24) = 0UL;
        p0 = (volatile u16 *)base;
        p1 = (volatile u16 *)(base + 4);
        win_bit = 2;
        mask_a = 0x00FD;
        bit_b = 1;
        mask_b = 0x00FE;
    } else if (win_id == 1U) {
        *(volatile u32 *)(base + 28) = 0UL;
        p0 = (volatile u16 *)(base + 8);
        p1 = (volatile u16 *)(base + 12);
        win_bit = 8;
        mask_a = 0x00F7;
        bit_b = 4;
        mask_b = 0x00FB;
    } else {
        return;
    }

    ctrl = base + 16UL;

    if (G_060C54DA > 352U) {
        p0[0] = x0;
        p1[0] = x1;
    } else {
        p0[0] = (u16)(x0 << 1);
        p1[0] = (u16)(x1 << 1);
    }
    p0[1] = y0;
    p1[1] = y1;

    if ((arg1 | arg2) != 0UL) {
        FUN_060b752c(arg1, arg2, ctrl, 0x0080, 127);
    }
    if ((arg3 | arg2) != 0UL) {
        FUN_060b752c(arg3, arg2, ctrl, bit_b, mask_b);
    }
    FUN_060b752c(arg2, 0xFFFFFFFFUL, ctrl, (s32)win_bit, mask_a);

    if ((arg2 & 0x00010000UL) != 0UL) {
        G_060C26DC = 3U;
    } else {
        G_060C26DC = G_060C3524;
    }

    if (G_060C54D8 == 0U) {
        G_060C54D8 = 1U;
    }
}
