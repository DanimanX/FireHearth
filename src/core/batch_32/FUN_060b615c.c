/* ROM 0x060B615C */
// @func 0x060B615C DECOMPILED
#include "sh2.h"

extern s32 FUN_06055ab4(s32 value, s32 scale);
extern s32 FUN_060b1c96(s32 value);

s32 FUN_060b615c(s32 input)
{
    s32 is_negative;
    s32 abs_input;
    s32 result;

    is_negative = (input & 0x80000000) ? 0 : 1;
    abs_input = is_negative ? input : -input;

    result = FUN_06055ab4(abs_input, 0x01680000);

    if (abs_input >= 0x010E0000) {
        result = -(0x01680000 - FUN_060b1c96(abs_input));
    } else if (abs_input >= 0x00B40000) {
        result = -(0xFF4C0000 + FUN_060b1c96(abs_input));
    } else if (abs_input >= 0x005A0000) {
        result = 0x00B40000 - abs_input;
        result = FUN_060b1c96(result);
    } else {
        result = abs_input;
    }

    if (result == 0x0000FFFF) {
        result = 0x00010000;
    }

    if (is_negative) {
        result = -result;
    }

    return result;
}
