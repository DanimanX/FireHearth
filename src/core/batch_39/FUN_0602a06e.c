/* ROM 0x0602A06E */
// @func 0x0602A06E DECOMPILED
#include "sh2.h"

extern void FUN_060ad1c8(u32 val);

void FUN_0602a06e(s16 idx, u8 val)
{
    s32 i;
    u32 v;
    s32 bit;
    u8 *flag_reg;
    u8 *ctrl_base;
    u16 cur;

    i = (s32)idx;
    v = (u32)val;
    *(u8 *)(0x060A16D4 + i) = val;

    if (v < 32) {
        FUN_060ad1c8((u32)(*(u16 *)(0x0606865E + ((i & 15) << 1))));
        return;
    }

    bit = (v == 32) ? 0 : 1;
    flag_reg = (u8 *)0x060C3568;
    ctrl_base = (u8 *)0x060C3528;

    switch (i) {
    case 0:
        *flag_reg |= 0x80;
        cur = *(u16 *)(ctrl_base + 12);
        *(u16 *)(ctrl_base + 12) = (u16)((cur & 0xFFFE) | bit);
        break;
    case 1:
        *flag_reg |= 0x80;
        cur = *(u16 *)(ctrl_base + 12);
        *(u16 *)(ctrl_base + 12) = (u16)((cur & 0xFFFD) | (bit << 1));
        break;
    case 2:
        *flag_reg |= 0x80;
        cur = *(u16 *)(ctrl_base + 12);
        *(u16 *)(ctrl_base + 12) = (u16)((cur & 0xFFFB) | (bit << 2));
        break;
    case 3:
        *flag_reg |= 0x80;
        cur = *(u16 *)(ctrl_base + 12);
        *(u16 *)(ctrl_base + 12) = (u16)((cur & 0xFFF7) | (bit << 3));
        break;
    default:
        break;
    }

    if (*(s16 *)0x060C54D8 == 0) {
        *(s16 *)0x060C54D8 = 1;
    }
}
