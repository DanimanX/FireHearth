/* Translation unit tu_06017fdc (0x06017FDC..0x06018650, 1652 bytes) */
#include "sh2.h"

extern s32 FUN_0601d138(s32 v, u32 a);

#define G_0605DA88 ((s8 *)0x0605DA88)
#define G_060BFC4E ((s8 *)0x060BFC4E)
#define G_0609AB09 (*(u8 *)0x0609AB09)
#define G_0609AB0A (*(u8 *)0x0609AB0A)

/* @func 0x06017FDC DECOMPILED */
s32 FUN_06017fdc(s32 a, s32 b)
{
    s8 x = *(s8 *)(0x0605DA88 + (s32)(s8)(a * 9) + (s32)(s8)(b * 3));
    s8 y = *(s8 *)(0x060BFC4E + (s32)(s8)(a * 10));

    return (x > y) ? -1 : 1;
}

/* @func 0x06018014 DECOMPILED */
s32 FUN_06018014(u32 row, u32 col)
{
    s32 a = (s8)(9 * row);
    s32 b = (s8)(3 * col);
    s32 c = (s8)(10 * row);
    s32 cell = *(s8 *)(G_0605DA88 + a + b);
    s32 limit = *(s8 *)(G_060BFC4E + c);

    if (cell > limit)
        return -1;

    return FUN_0601d138(-cell, row);
}

/* @func 0x0601805C DECOMPILED */
void FUN_0601805c(u32 value)
{
    G_0609AB09 = (u8)value;
    if (value == 0)
        G_0609AB0A = 0;
}
