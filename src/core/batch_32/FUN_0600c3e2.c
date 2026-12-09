/* ROM 0x0600C3E2 */
// @func 0x0600C3E2 DECOMPILED
#include "sh2.h"

extern s32 FUN_06055958(s32 a, s32 b);

#define G_0600C54E (*(s16 *)0x0600C54E)

s32 FUN_0600c3e2(s32 dx, s32 dy)
{
    s32 dx_shifted;
    s32 dy_shifted;
    s32 dx_abs;
    s32 dy_abs;
    s32 result;

    dx_shifted = (s16)(dx >> 16);
    dy_shifted = (s16)(dy >> 16);

    if (dx_shifted == 0 && dy_shifted == 0)
        return 0;

    dx_abs = (dx_shifted >= 0) ? dx_shifted : -dx_shifted;
    dy_abs = (dy_shifted >= 0) ? dy_shifted : -dy_shifted;

    if (dy_abs > dx_abs) {
        result = FUN_06055958(dy_abs, dx_abs);
        result = G_0600C54E - result;
    } else {
        result = FUN_06055958(dx_abs, dy_abs);
    }

    if (dx_shifted < 0)
        result = -result;

    return result;
}
