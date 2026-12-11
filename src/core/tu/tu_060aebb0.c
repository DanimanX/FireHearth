/* Translation unit tu_060aebb0 (0x060AEBB0..0x060AEEB0, 768 bytes) */
#include "sh2.h"

extern void FUN_060ac7b2(void);
extern void FUN_060b752c(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4);

#define G_060C3BC0     (*(volatile u32 *)0x060C3BC0)
#define G_060C3BCC_U16 (*(u16 *)0x060C3BCC)
#define G_060C3BCE     (*(u16 *)0x060C3BCE)
#define G_060C3BD0     (*(u16 *)0x060C3BD0)
#define G_060C54F8     (*(volatile u16 *)0x060C54F8)
#define G_060C54FC     (*(u32 *)0x060C54FC)
#define G_060C5500     (*(s32 *)0x060C5500)
#define G_060C5504     (*(s32 *)0x060C5504)
#define G_060C5508     (*(u32 *)0x060C5508)
#define G_060C550C     (*(u32 *)0x060C550C)
#define G_060C5514     (*(u32 *)0x060C5514)
#define G_25D00000     (*(u16 *)0x25D00000)
#define G_25D00002     (*(u16 *)0x25D00002)
#define G_25D00010     (*(u16 *)0x25D00010)
#define G_25F80004     (*(volatile u16 *)0x25F80004)

#define G_060C54DA     (*(u16 *)0x060C54DA)
#define G_060C26DC     (*(u16 *)0x060C26DC)
#define G_060C3524     (*(u16 *)0x060C3524)
#define G_060C54D8     (*(u16 *)0x060C54D8)

/* @func 0x060AEBB0 DECOMPILED */
void FUN_060aebb0(void)
{
    if (G_060C54F8 == 2) {
        if (G_060C5508 != 0) {
            FUN_060ac7b2();
            G_060C3BC0 = 2;
        }
    } else if (G_060C54F8 == 3) {
        if (G_060C5508 != 0) {
            G_25D00000 = (u32)G_060C3BCC_U16 | 8;
            G_25D00002 = (u32)G_060C3BCE | 3;
            FUN_060ac7b2();
            G_060C3BC0 = 3;
        }
    } else if (G_060C54F8 == 0) {
        FUN_060ac7b2();
        G_060C5508 = 0;
    } else {
        G_060C5504++;
        if (G_060C54FC == 1) {
            if (G_060C5500 - 1 <= G_060C5504) {
                G_25D00002 = (u16)((u32)G_060C3BCE | 2);
            }
        }
        if (G_060C5500 <= G_060C5504) {
            if (G_060C5508 != 0) {
                FUN_060ac7b2();
                G_060C3BC0 = 1;
            }
            G_060C5504 = 0;
        }
    }
}

/* @func 0x060AEC94 DECOMPILED */
void FUN_060aec94(void)
{
    volatile u16 tmp;

    if (G_060C3BD0 != 0) {
        tmp = G_25F80004;
        if ((tmp & 2) != 0) {
            G_25D00002 = (u16)(G_060C3BCE | 12);
        } else {
            G_25D00002 = (u16)(G_060C3BCE | 8);
        }
        G_060C3BC0 = 0;
        G_060C5508 = 0;
        return;
    }

    if (G_060C3BC0 == 0) {
        return;
    }

    if (G_060C3BC0 == 2 && G_060C5514 != 0 && (G_25D00010 & 2) == 0) {
        G_060C550C = 1;
    } else {
        if (G_060C3BC0 == 3) {
            G_25D00000 = G_060C3BCC_U16;
        } else {
            G_25D00002 = (u16)(G_060C3BCE | 3);
        }
        G_060C3BC0 = 0;
        G_060C550C = 0;
    }
    G_060C5508 = 0;
}

/* Configures VDP2 window 0 or window 1 bounds at 0x060C26EC (doubling X
 * coordinates when display width 0x060C54DA <= 352), updates window control
 * bits via FUN_060b752c, and marks the dirty flag at 0x060C54D8. */
/* @func 0x060AED60 DECOMPILED */
void FUN_060aed60(u8 win_id, u32 arg1, u32 arg2, u32 arg3, u16 x0, u16 y0, u16 x1, u16 y1)
{
    u32 base;
    u16 *p0;
    u16 *p1;
    u32 ctrl;
    s8 win_bit;
    s32 mask_a;
    s32 bit_b;
    s32 mask_b;

    base = 0x060C26ECUL;

    switch (win_id) {
    case 0:
        *(u32 *)(base + 24) = 0UL;
        p0 = (u16 *)base;
        p1 = (u16 *)(base + 4);
        win_bit = 2;
        mask_a = 0x00FD;
        bit_b = 1;
        mask_b = 0x00FE;
        break;
    case 1:
        *(u32 *)(base + 28) = 0UL;
        p0 = (u16 *)(base + 8);
        p1 = (u16 *)(base + 12);
        win_bit = 8;
        mask_a = 0x00F7;
        bit_b = 4;
        mask_b = 0x00FB;
        break;
    default:
        return;
    }

    ctrl = base + 16UL;

    if (G_060C54DA > 352) {
        p0[0] = x0;
        p1[0] = x1;
    } else {
        p0[0] = (u16)(x0 << 1);
        p1[0] = (u16)(x1 << 1);
    }
    p0[1] = y0;
    p1[1] = y1;

    if ((arg1 | arg2) != 0) {
        FUN_060b752c(arg1, arg2, ctrl, 0x0080, 127);
    }
    if ((arg3 | arg2) != 0) {
        FUN_060b752c(arg3, arg2, ctrl, bit_b, mask_b);
    }
    FUN_060b752c(arg2, -1, ctrl, (s32)win_bit, mask_a);

    arg2 &= 0x00010000UL;
    if (arg2 != 0) {
        G_060C26DC = 3;
    } else {
        G_060C26DC = G_060C3524;
    }

    if (G_060C54D8 == 0) {
        G_060C54D8 = 1;
    }
}
