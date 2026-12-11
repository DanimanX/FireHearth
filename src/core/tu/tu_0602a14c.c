/* Translation unit tu_0602a14c (0x0602A14C..0x0602A248) */
#include "sh2.h"

#define G_060A16CC 0x060A16CCu
#define G_060A16D0 0x060A16D0u
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3532 (*(volatile u16 *)0x060C3532)
#define G_060C3536 (*(volatile u16 *)0x060C3536)
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

/* @func 0x0602A14C DECOMPILED */
void FUN_0602a14c(u32 mode, u32 value)
{
    s32 m = (s16)mode;
    s32 v = (s16)value;

    *(volatile u8 *)(G_060A16CC + m) = (u8)value;
    switch (m) {
    case 0:
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFFC) | (u16)value;
        break;
    case 1:
        v <<= 2;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFF3) | (u16)v;
        break;
    case 2:
        v <<= 4;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFCF) | (u16)v;
        break;
    case 3:
        v <<= 6;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFF3F) | (u16)v;
        break;
    }
    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}

/* @func 0x0602A1CA DECOMPILED */
void FUN_0602a1ca(s16 index, s16 value)
{
    u16 v;

    *(volatile u8 *)(G_060A16D0 + (s32)index) = (u8)value;

    switch (index) {
    case 0:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFFC) | (u16)value);
        break;
    case 1:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFF3) | ((u16)value << 2));
        break;
    case 2:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFCF) | ((u16)value << 4));
        break;
    case 3:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFF3F) | ((u16)value << 6));
        break;
    default:
        break;
    }

    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}
