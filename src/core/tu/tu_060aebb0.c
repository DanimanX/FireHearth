/* Translation unit tu_060aebb0 (0x060AEBB0..0x060AEEB0, 768 bytes) */
#include "sh2.h"

extern void FUN_060ac7b2(u32 param);
extern void FUN_060b752c(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4);

#define G_060C3BC0     (*(u32 *)0x060C3BC0)
#define G_060C3BCC_U16 (*(u16 *)0x060C3BCC)
#define G_060C3BCC_U32 (*(u32 *)0x060C3BCC)
#define G_060C3BCE     (*(u16 *)0x060C3BCE)
#define G_060C3BD0     (*(u32 *)0x060C3BD0)
#define G_060C54F8     (*(u16 *)0x060C54F8)
#define G_060C54FC     (*(u32 *)0x060C54FC)
#define G_060C5500     (*(u32 *)0x060C5500)
#define G_060C5504     (*(u32 *)0x060C5504)
#define G_060C5508     (*(u32 *)0x060C5508)
#define G_060C550C     (*(u32 *)0x060C550C)
#define G_060C5514     (*(u32 *)0x060C5514)
#define G_25D00002     (*(u16 *)0x25D00002)
#define G_25D00010     (*(u16 *)0x25D00010)
#define G_25F80004     (*(u16 *)0x25F80004)

#define G_060C54DA     (*(volatile u16 *)0x060C54DA)
#define G_060C26DC     (*(volatile u16 *)0x060C26DC)
#define G_060C3524     (*(volatile u16 *)0x060C3524)
#define G_060C54D8     (*(volatile u16 *)0x060C54D8)

/* @func 0x060AEBB0 DECOMPILED */
void FUN_060aebb0(void)
{
    u32 *state_ptr;
    u32 *counter_ptr;
    u32 *result_ptr;
    u32 *config_ptr;
    u16 *param1_ptr;
    u16 *param2_ptr;
    u32 temp;
    u32 temp2;

    config_ptr = (u32 *)0x060C3BC0;
    counter_ptr = (u32 *)0x060C5508;
    param1_ptr = (u16 *)0x060C3BCE;
    param2_ptr = (u16 *)0x060C5504;
    state_ptr = (u32 *)0x060C54F8;

    if (G_060C54F8 != 2) {
        if (G_060C54F8 != 3) {
            if (G_060C54F8 != 0) {
                temp = *param2_ptr;
                temp = temp + 1;
                *param2_ptr = temp;

                if (G_060C54FC == 1) {
                    temp2 = *param2_ptr;
                    temp2 = temp2 - 1;
                    if ((s32)temp2 <= (s32)*counter_ptr) {
                        temp = *param1_ptr;
                        temp = temp | 2;
                        *param1_ptr = (u16)temp;
                    }
                }
            } else {
                FUN_060ac7b2(0);
                *counter_ptr = 0;
            }
        } else {
            if (*counter_ptr == 0) {
                return;
            }
            temp = G_060C3BCC_U16;
            temp = temp | 8;
            G_060C3BCC_U16 = (u16)temp;
            temp = *param1_ptr;
            temp = temp | 3;
            FUN_060ac7b2(temp);
            *config_ptr = 3;
        }
    } else {
        if (*counter_ptr == 0) {
            return;
        }
        FUN_060ac7b2(0);
        *config_ptr = 2;
    }
}

/* @func 0x060AEC94 DECOMPILED */
void FUN_060aec94(void)
{
    u32 *dest_ptr;
    u16 *config_ptr;
    u16 *mode_ptr;
    u32 *source_ptr;
    u32 value;
    u32 result;

    dest_ptr = &G_060C3BC0;
    config_ptr = &G_060C3BCE;
    mode_ptr = &G_25D00002;
    source_ptr = &G_060C3BD0;

    value = *source_ptr;
    if (value == 0) {
        result = 0;
    } else {
        value = *(&G_25F80004);
        if ((value & 2) != 0) {
            result = *config_ptr | 12;
        } else {
            result = *config_ptr | 8;
        }
    }

    *mode_ptr = (u16)result;
    *dest_ptr = result;
    G_060C5508 = result;

    value = *source_ptr;
    if (value == 0) {
        return;
    }

    if (value == 2) {
        value = G_060C5514;
        if (value != 0) {
            value = G_25D00010;
            if ((value & 2) != 0) {
                G_060C550C = 1;
                return;
            }
        }
    }

    if (value == 3) {
        G_060C3BCC_U32 = 1;
    }
}

/* Configures VDP2 window 0 or window 1 bounds at 0x060C26EC (doubling X
 * coordinates when display width 0x060C54DA <= 352), updates window control
 * bits via FUN_060b752c, and marks the dirty flag at 0x060C54D8. */
/* @func 0x060AED60 DECOMPILED */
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
