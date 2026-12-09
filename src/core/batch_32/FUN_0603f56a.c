/* ROM 0x0603F56A */
// @func 0x0603F56A DECOMPILED
#include "sh2.h"

extern s32 FUN_06055958(s32 a, s32 b, s32 c, s32 d);

void FUN_0603f56a(u16 *p, u16 *q, u16 *r, u16 *s)
{
    s32 val1, val2, val3, val4, val5, val6;
    s32 result1, result2, result3, result4;
    s32 temp;

    val1 = *(s16 *)(p + 4) - *(s16 *)(q + 2) + 1;
    val2 = *(s16 *)(r + 2) - *(s16 *)(q + 4) + 1;
    val3 = *(s16 *)(p + 2) - *(s16 *)(r + 2) + 1;
    val4 = *(s16 *)(p + 4) - *(s16 *)(r + 4) + 1;
    val5 = *(s16 *)(q + 2) - *(s16 *)(p + 2) + 1;
    val6 = *(s16 *)(q + 4) - *(s16 *)(p + 4) + 1;

    result1 = FUN_06055958(val1, *(s16 *)s, val2, val3);
    *(s16 *)s = result1 + val4;

    result2 = FUN_06055958(val5, *(s16 *)(s + 2), val6, val2);
    *(s16 *)(s + 2) = result2 + val3;

    result3 = FUN_06055958(val1, *(s16 *)(s + 4), val2, val4);
    *(s16 *)(s + 4) = result3 + val4;

    result4 = FUN_06055958(val5, *(s16 *)(s + 6), val6, val3);
    *(s16 *)(s + 6) = result4 + val3;

    if (*(s16 *)(s + 4) < *(s16 *)(s + 6)) {
        *(s16 *)(s + 6) = *(s16 *)(s + 6) - 1;
    }

    if (*(s16 *)(s + 2) < *(s16 *)(s + 6)) {
        *(s16 *)(s + 6) = *(s16 *)(s + 6) - 1;
    }
}
