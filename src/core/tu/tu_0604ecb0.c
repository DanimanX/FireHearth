/* Translation unit tu_0604ecb0 (0x0604ECB0..0x0604EDE8) */
#include "sh2.h"

extern u32 FUN_06055958(u32 a, u32 b);
extern u32 FUN_060088c4(u32 value);
extern u32 FUN_06008edc(u32 obj, u32 field);
extern u32 FUN_06009108(u32 obj, u32 field);
extern u32 FUN_0600b432(u32 obj);

#define TAB_060A9888 ((const u8 *)0x060A9888)

/* @func 0x0604ECB0 DECOMPILED */
u32 FUN_0604ecb0(u32 a, u32 b)
{
    s32 sa = (s16)a;
    s32 sb = (s16)b;
    u32 na = a;
    u32 nb = b;
    u32 x;
    u32 y;
    u32 r;

    if (sa == 0 && sb == 0)
        return 64;
    if (sa < 0)
        na = 0 - na;
    if (sb < 0)
        nb = 0 - nb;
    x = (u16)na;
    y = (u16)nb;
    if (x >= y) {
        u32 t = FUN_06055958(x, y << 8);

        r = TAB_060A9888[(u16)t];
    } else {
        u32 t = FUN_06055958(x << 8, y);

        r = 64 - TAB_060A9888[(u16)t];
    }
    if (sa < 0)
        r = 0x80 - r;
    if (sb < 0)
        r = 0x100 - r;
    return r;
}

/* @func 0x0604ED26 DECOMPILED */
void FUN_0604ed26(u8 *obj)
{
    obj[16] = 0;
    obj[17] = 0;

    FUN_060088c4(*(u16 *)(obj + 20));
    FUN_06008edc((u32)obj, *(u32 *)(obj + 188));
    FUN_06009108((u32)obj, *(u32 *)(obj + 192));
    FUN_0600b432((u32)(obj + 40));
    FUN_0600b432((u32)(obj + 52));

    *(u32 *)(obj + 72) = 0;
    *(u16 *)(obj + 78) = 0;
    *(u16 *)(obj + 80) = 0;
    obj[85] = 0;
    *(u16 *)(obj + 82) = 0;

    *(u32 *)(obj + 100) = *(u32 *)(obj + 120);
    *(u32 *)(obj + 104) = *(u32 *)(obj + 124);

    *(u16 *)(obj + 128) &= 0xFFFD;
    *(u16 *)(obj + 128) &= 0xFFBF;
    *(u16 *)(obj + 128) &= 0xFF7F;
    *(u16 *)(obj + 130) |= 4;
    *(u16 *)(obj + 18) = 900;
}
