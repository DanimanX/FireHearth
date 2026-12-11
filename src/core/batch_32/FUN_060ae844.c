/* ROM 0x060AE844 */
// @func 0x060AE844 DECOMPILED
#include "sh2.h"

extern void FUN_060563cc(u32 channel, u32 arg1, u32 arg2);

#define G_060AE958 ((u16)0x0100u)
#define G_060AEA64 ((u16)0x0080u)
#define G_060AEA78 (0x00080000UL)

void FUN_060ae844(u32 flags)
{
    u32 mask_ffef = 0x0000FFEF;
    u32 mask_ffdf = 0x0000FFDF;
    u32 mask_fffb = 0x0000FFFB;
    u32 mask_fff7 = 0x0000FFF7;
    u32 mask_feff = 0x0000FEFF;
    u32 mask_fffe = 0x0000FFFE;
    u32 mask_fffd = 0x0000FFFD;
    u32 bit1 = 1;
    u32 bit2 = 2;
    u32 bit4 = 4;
    u32 bit8 = 8;
    u32 bit16 = 16;
    u32 bit32 = 32;
    u32 reg_base;
    u32 reg_offset;
    u32 val;
    u32 tmp;

    FUN_060563cc(bit1, bit1, mask_fffe);

    reg_offset = 0x060C3528;
    reg_base = 0x060C3568;

    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_feff;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_fffd;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_fffb;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_fff7;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_offset + 2) = val;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = (val & 0xFFFF) & mask_ffdf;
    *(u16 *)(reg_offset + 2) = val;

    if (flags >= 0)
        return;

    FUN_060563cc(bit1, bit1, reg_base);
    val = *(u16 *)(reg_offset + 2);
    val = ((val & 0xFFFF) & mask_feff) | G_060AE958;
    tmp = bit4 & flags;
    val = val & tmp;
    *(u16 *)(reg_offset + 2) = val;

    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_ffef) | bit1;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = flags & bit2;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_ffef) | bit1;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = bit8 & flags;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_fffd) | bit2;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = G_060AEA64 & flags;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_fffd) | bit2;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = bit16 & flags;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_fffb) | bit4;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = bit32 & flags;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_fff7) | bit8;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = flags & bit1;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = ((val & 0xFFFF) & mask_ffef) | bit16;
        *(u16 *)(reg_offset + 2) = val;
    }

    tmp = flags & G_060AEA78;
    if (tmp) {
        FUN_060563cc(bit1, bit1, reg_base);
        val = *(u16 *)(reg_offset + 2);
        val = (u16)(((val & 0xFFFF) & 0xFFDF) | 0x20);
        *(u16 *)(reg_offset + 2) = val;
    }
}
