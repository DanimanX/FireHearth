/* ROM 0x0601AAD2 */
// @func 0x0601AAD2 DECOMPILED
#include "sh2.h"

extern void FUN_0601a6c8(s32 x0, s32 y0, s32 x1, s32 y1);
extern void FUN_0601afd6(s32 x, s32 y, s32 ch);
extern void FUN_0601b10c(s32 *digits, s32 value, s32 base);
extern void FUN_0601ae0c(void);

void FUN_0601aad2(void)
{
    s32 digits[8];
    u8 *base;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *p3;
    u8 *p4;

    FUN_0601a6c8(14, 190, 312, 216);

    /* Row 1 (y = 192): ACTPL=xxx EN=xxx NP=xxx MP=xxx BG=xxx */
    FUN_0601afd6(16, 192, 'A');
    FUN_0601afd6(24, 192, 'C');
    FUN_0601afd6(32, 192, 'T');
    FUN_0601afd6(40, 192, 'P');
    FUN_0601afd6(48, 192, 'L');
    FUN_0601afd6(56, 192, '=');

    base = (u8 *)0x060A1368;
    p0 = base;
    FUN_0601b10c(digits, p0[17], 10);
    FUN_0601afd6(64, 192, digits[2]);
    FUN_0601afd6(72, 192, digits[1]);
    FUN_0601afd6(80, 192, digits[0]);

    FUN_0601afd6(96, 192, 'E');
    FUN_0601afd6(104, 192, 'N');
    FUN_0601afd6(112, 192, '=');

    p1 = base + 20;
    FUN_0601b10c(digits, p1[17], 10);
    FUN_0601afd6(120, 192, digits[2]);
    FUN_0601afd6(128, 192, digits[1]);
    FUN_0601afd6(136, 192, digits[0]);

    FUN_0601afd6(152, 192, 'N');
    FUN_0601afd6(160, 192, 'P');
    FUN_0601afd6(168, 192, '=');

    p2 = base + 40;
    FUN_0601b10c(digits, p2[17], 10);
    FUN_0601afd6(176, 192, digits[2]);
    FUN_0601afd6(184, 192, digits[1]);
    FUN_0601afd6(192, 192, digits[0]);

    FUN_0601afd6(208, 192, 'M');
    FUN_0601afd6(216, 192, 'P');
    FUN_0601afd6(224, 192, '=');

    p3 = base + 60;
    FUN_0601b10c(digits, p3[17], 10);
    FUN_0601afd6(232, 192, digits[2]);
    FUN_0601afd6(240, 192, digits[1]);
    FUN_0601afd6(248, 192, digits[0]);

    FUN_0601afd6(264, 192, 'B');
    FUN_0601afd6(272, 192, 'G');
    FUN_0601afd6(280, 192, '=');

    p4 = base + 80;
    FUN_0601b10c(digits, p4[17], 10);
    FUN_0601afd6(288, 192, digits[2]);
    FUN_0601afd6(296, 192, digits[1]);
    FUN_0601afd6(304, 192, digits[0]);

    /* Row 2 (y = 200): PL=xxx EN=xxx NP=xxx MP=xxx BG=xxx */
    FUN_0601afd6(40, 200, 'P');
    FUN_0601afd6(48, 200, 'L');
    FUN_0601afd6(56, 200, '=');

    FUN_0601b10c(digits, p0[18], 10);
    FUN_0601afd6(64, 200, digits[2]);
    FUN_0601afd6(72, 200, digits[1]);
    FUN_0601afd6(80, 200, digits[0]);

    FUN_0601afd6(96, 200, 'E');
    FUN_0601afd6(104, 200, 'N');
    FUN_0601afd6(112, 200, '=');

    FUN_0601b10c(digits, p1[18], 10);
    FUN_0601afd6(120, 200, digits[2]);
    FUN_0601afd6(128, 200, digits[1]);
    FUN_0601afd6(136, 200, digits[0]);

    FUN_0601afd6(152, 200, 'N');
    FUN_0601afd6(160, 200, 'P');
    FUN_0601afd6(168, 200, '=');

    FUN_0601b10c(digits, p2[18], 10);
    FUN_0601afd6(176, 200, digits[2]);
    FUN_0601afd6(184, 200, digits[1]);
    FUN_0601afd6(192, 200, digits[0]);

    FUN_0601afd6(208, 200, 'M');
    FUN_0601afd6(216, 200, 'P');
    FUN_0601afd6(224, 200, '=');

    FUN_0601b10c(digits, p3[18], 10);
    FUN_0601afd6(232, 200, digits[2]);
    FUN_0601afd6(240, 200, digits[1]);
    FUN_0601afd6(248, 200, digits[0]);

    FUN_0601afd6(264, 200, 'B');
    FUN_0601afd6(272, 200, 'G');
    FUN_0601afd6(280, 200, '=');

    FUN_0601b10c(digits, p4[18], 10);
    FUN_0601afd6(288, 200, digits[2]);
    FUN_0601afd6(296, 200, digits[1]);
    FUN_0601afd6(304, 200, digits[0]);

    FUN_0601ae0c();
}
