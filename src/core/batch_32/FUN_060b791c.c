/* ROM 0x060B791C */
// @func 0x060B791C DECOMPILED
#include "sh2.h"

extern s32 FUN_060b7828(u32 mask);
extern s32 FUN_060b79f6(u32 arg);
extern s32 FUN_060b79c4(u32 arg, u32 *ptr);
extern s32 FUN_060b7a24(u32 arg);

#define G_060C4744 (*(u16 *)0x060C4744)
#define G_25890008 (*(u16 *)0x25890008)
#define G_060B7994 (*(u16 *)0x060B7994)

s32 FUN_060b791c(u32 port_mask, u32 arg2, u32 arg3)
{
    u16 reg_val;
    u16 mask_val;
    u16 result;
    s32 status;
    u8 byte_val;

    reg_val = G_060C4744;
    mask_val = G_25890008;
    reg_val |= mask_val;
    G_060C4744 = reg_val;

    reg_val = G_060C4744;
    if ((reg_val & port_mask) != port_mask) {
        return -1;
    }

    reg_val = G_060C4744;
    if ((reg_val & 1) == 0) {
        return -2;
    }

    FUN_060b7828(~(port_mask | 1));

    reg_val = G_060C4744;
    reg_val &= 0xFFFE;
    G_060C4744 = reg_val;

    FUN_060b79f6(arg2);
    FUN_060b79c4(1, &arg3);

    status = FUN_060b7a24(arg3);
    if (status != 0) {
        return status;
    }

    byte_val = *(u8 *)arg3;

    if ((u16)byte_val != G_060B7994) {
        status = -5;
    } else {
        status = 0;
    }

    if ((byte_val & 0x80) != 0) {
        status = -6;
    }

    if (status != 0) {
        G_060C4744 &= ~port_mask;
    }

    return status;
}
