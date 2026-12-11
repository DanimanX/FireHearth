/* Translation unit tu_0602a670 (0x0602A670..0x0602AAC8) */
#include "sh2.h"

extern void FUN_060a9b60(u32 src, u32 dst, u32 len);
extern s32 FUN_060b1b94(u32 a, u32 b);
extern void FUN_06007bac(void);

#define G_060A4788 ((volatile u32 *)0x060A4788)
#define G_060A4784 (*(const volatile u16 *)0x060A4784)
#define G_0609C1EC (*(vu16 *)0x0609C1EC)
#define G_0608F0A4 (*(vu16 *)0x0608F0A4)
#define G_0608F0A6 (*(vu16 *)0x0608F0A6)

/* @func 0x0602A670 DECOMPILED */
void FUN_0602a670(void)
{
    if (G_060A4788[4] == 0 && G_060A4788[5] == 0)
        return;

    if (G_060A4788[0] == G_060A4788[1]) {
        if (G_060A4788[4] != 0)
            FUN_060a9b60(G_060A4788[0], G_060A4788[2], G_060A4788[4]);
        else if (G_060A4784 != 0)
            FUN_060a9b60(G_060A4788[1], G_060A4788[3], G_060A4788[5]);
    } else {
        if (G_060A4788[4] != 0)
            FUN_060a9b60(G_060A4788[0], G_060A4788[2], G_060A4788[4]);
        if (G_060A4788[5] != 0)
            FUN_060a9b60(G_060A4788[1], G_060A4788[3], G_060A4788[5]);
    }

    G_060A4788[5] = 0;
    G_060A4788[4] = 0;
}

/* @func 0x0602A810 DECOMPILED */
void FUN_0602a810(s16 count, u32 scale_r, u32 scale_g, u32 scale_b,
                  u16 *dst, u16 *src)
{
    u32 raw;
    s16 r;
    s32 g;
    s32 b;
    u32 g_in;
    u32 b_in;

    while (count-- != 0) {
        raw = *src;
        g_in = (raw & 0x03E0) << 11;
        b_in = (raw & 0x7C00) << 6;

        r = (s16)((u32)FUN_060b1b94((raw & 31) << 16, scale_r) >> 16);
        g = FUN_060b1b94(g_in, scale_g) >> 11;
        b = FUN_060b1b94(b_in, scale_b) >> 6;

        if ((u16)r > 31)
            r = 31;
        if ((u16)g > 0x03E0)
            g = 0x03E0;
        if ((u16)b > 0x7C00)
            b = 0x7C00;

        *dst = (*dst & 0x8000) | (*src & 0x8000) |
               ((u16)r & 31) | ((u16)g & 0x03E0) | ((u16)b & 0x7C00);
        dst++;
        src++;
    }
}

/* @func 0x0602A90E DECOMPILED */
void FUN_0602a90e(void)
{
    s16 i;

    if (G_0609C1EC == 1) {
        G_0608F0A4 = 0;
        G_0608F0A6 = 0;

        for (i = 0; i < *(volatile s16 *)0x0609CCF6; i++)
            *(u16 *)(0x0609CD0C + (s32)i * 2) =
                *(u16 *)(*(volatile u32 *)0x0609CD08 + (s32)i * 2);

        FUN_0602a810(*(volatile s16 *)0x0609CCF6, *(u32 *)0x0609CCF8,
                     *(u32 *)0x0609CCFC, *(u32 *)0x0609CD00,
                     *(u16 **)0x0609CD04, *(u16 * volatile *)0x0609CD08);

        FUN_06007bac();
        G_0608F0A4 = 1;
    }

    G_0609C1EC = 0;
}
