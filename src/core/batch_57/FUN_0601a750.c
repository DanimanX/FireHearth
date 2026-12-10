/* ROM 0x0601A750 */
// @func 0x0601A750 DECOMPILED
#include "sh2.h"

extern void FUN_0601a6c8(s32 x0, s32 y0, s32 x1, s32 y1);
extern void FUN_0601afd6(s32 x, s32 y, s32 ch);
extern void FUN_0601b10c(s32 *digits, s32 value, s32 base);
extern void FUN_0600bfd6(s32 *out_x, s32 *out_y, s32 x, s32 y, s32 z);
extern s32  FUN_0602ba1e(s32 x, s32 y, s32 layer);

void FUN_0601a750(void)
{
    s32 digits[8];
    s32 val_x;
    s32 val_y;
    u8 *base;
    u8 *obj;
    s32 tile;

    /* Draw background box for the debug status bar */
    FUN_0601a6c8(14, 198, 312, 216);

    /* Stage number ("S" + 2 decimal digits) */
    FUN_0601afd6(16, 200, 'S');
    FUN_0601afd6(24, 200, *(s16 *)0x060BFBCC / 10);
    FUN_0601afd6(32, 200, *(s16 *)0x060BFBCC % 10);

    /* Map number ("M" + 2 decimal digits) */
    FUN_0601afd6(16, 208, 'M');
    FUN_0601afd6(24, 208, *(s16 *)0x060A1478 / 10);
    FUN_0601afd6(32, 208, *(s16 *)0x060A1478 % 10);

    /* Player/object position ("POS=XXX.XXXX:XXX.XXXX") */
    base = *(u8 **)0x060A481C;
    val_x = *(s32 *)(base + 28);
    val_y = *(s32 *)(base + 32);

    FUN_0601afd6(48, 200, 'P');
    FUN_0601afd6(56, 200, 'O');
    FUN_0601afd6(64, 200, 'S');
    FUN_0601afd6(72, 200, '=');

    FUN_0601b10c(digits, val_x, 16);
    FUN_0601afd6(80, 200, digits[6]);
    FUN_0601afd6(88, 200, digits[5]);
    FUN_0601afd6(96, 200, digits[4]);
    FUN_0601afd6(104, 200, '.');
    FUN_0601afd6(112, 200, digits[3]);
    FUN_0601afd6(120, 200, digits[2]);
    FUN_0601afd6(128, 200, digits[1]);
    FUN_0601afd6(136, 200, digits[0]);
    FUN_0601afd6(144, 200, ':');

    FUN_0601b10c(digits, val_y, 16);
    FUN_0601afd6(152, 200, digits[6]);
    FUN_0601afd6(160, 200, digits[5]);
    FUN_0601afd6(168, 200, digits[4]);
    FUN_0601afd6(176, 200, '.');
    FUN_0601afd6(184, 200, digits[3]);
    FUN_0601afd6(192, 200, digits[2]);
    FUN_0601afd6(200, 200, digits[1]);
    FUN_0601afd6(208, 200, digits[0]);

    /* Scroll position ("SCL=XXX.XXXX:XXX.XXXX") */
    val_x = *(s32 *)0x060A1458;
    val_y = *(s32 *)0x060A145C;

    FUN_0601afd6(48, 208, 'S');
    FUN_0601afd6(56, 208, 'C');
    FUN_0601afd6(64, 208, 'L');
    FUN_0601afd6(72, 208, '=');

    FUN_0601b10c(digits, val_x, 16);
    FUN_0601afd6(80, 208, digits[6]);
    FUN_0601afd6(88, 208, digits[5]);
    FUN_0601afd6(96, 208, digits[4]);
    FUN_0601afd6(104, 208, '.');
    FUN_0601afd6(112, 208, digits[3]);
    FUN_0601afd6(120, 208, digits[2]);
    FUN_0601afd6(128, 208, digits[1]);
    FUN_0601afd6(136, 208, digits[0]);
    FUN_0601afd6(144, 208, ':');

    FUN_0601b10c(digits, val_y, 16);
    FUN_0601afd6(152, 208, digits[6]);
    FUN_0601afd6(160, 208, digits[5]);
    FUN_0601afd6(168, 208, digits[4]);
    FUN_0601afd6(176, 208, '.');
    FUN_0601afd6(184, 208, digits[3]);
    FUN_0601afd6(192, 208, digits[2]);
    FUN_0601afd6(200, 208, digits[1]);
    FUN_0601afd6(208, 208, digits[0]);

    /* Layer ("L") and priority ("P") from player sub-struct */
    obj = *(u8 **)0x060A481C + 20;

    FUN_0601b10c(digits, (s32)*(s8 *)(obj + 76), 10);
    FUN_0601afd6(224, 200, 'L');
    FUN_0601afd6(232, 200, digits[0]);

    FUN_0601b10c(digits, (s32)(*(s8 *)(obj + 142) >> 4), 10);
    FUN_0601afd6(224, 208, 'P');
    FUN_0601afd6(232, 208, digits[0]);

    /* World-to-tile lookup and 8-hex-digit attribute display */
    FUN_0600bfd6(&val_x, &val_y,
                 *(s32 *)(obj + 8), *(s32 *)(obj + 12), *(s32 *)(obj + 16));
    tile = FUN_0602ba1e(val_x, val_y, (s32)*(s8 *)(obj + 76));

    FUN_0601b10c(digits, tile, 16);
    FUN_0601afd6(248, 200, digits[7]);
    FUN_0601afd6(256, 200, digits[6]);
    FUN_0601afd6(264, 200, digits[5]);
    FUN_0601afd6(272, 200, digits[4]);
    FUN_0601afd6(280, 200, digits[3]);
    FUN_0601afd6(288, 200, digits[2]);
    FUN_0601afd6(296, 200, digits[1]);
    FUN_0601afd6(304, 200, digits[0]);
}
