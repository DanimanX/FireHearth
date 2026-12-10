/* ROM 0x06030CEC */
// @func 0x06030CEC DECOMPILED
#include "sh2.h"

extern void FUN_06030dd4(u32 a, u32 b, u32 c, u32 d);
extern void FUN_06030d8a(u32 a, u32 b, u32 c, u32 d);

void FUN_06030cec(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5)
{
    s16 param_width;
    s16 param_height;
    s16 rounded_width;
    s16 rounded_height;
    s16 loop_counter;
    s16 loop_limit;
    s16 row_offset;
    s16 col_offset;
    s16 temp;
    s16 temp2;
    u32 shift_amount;
    u32 compare_val;

    param_width = (s16)arg0;
    param_height = (s16)arg5;

    rounded_width = param_width;
    if (param_width >= 0) {
        rounded_width = (param_width + 3) >> 2;
        rounded_width = rounded_width >> 1;
        rounded_width = rounded_width >> 1;
        FUN_06030dd4(0, 0, param_height, 12);
    }

    rounded_height = param_height;
    if (rounded_height >= 0) {
        rounded_height = (rounded_height + 3) >> 2;
        rounded_height = rounded_height >> 1;
        rounded_height = rounded_height >> 1;
    }

    loop_counter = 0;
    loop_limit = rounded_width;
    row_offset = 0;
    while (loop_counter < loop_limit) {
        col_offset = 0;
        do {
            shift_amount = row_offset >> 5;
            compare_val = (s16)(col_offset + 32);
            FUN_06030d8a(0, 0, shift_amount, 14);
            col_offset += 32;
            loop_counter++;
        } while ((s16)compare_val <= (s16)loop_counter);
        row_offset += 4;
    }

    temp = rounded_height;
    temp2 = rounded_width * 4;
    temp2 = temp2 << 1;

    loop_counter = 0;
    row_offset = temp2;
    while (loop_counter < temp) {
        col_offset = 0;
        do {
            shift_amount = row_offset >> 3;
            compare_val = (s16)(col_offset + 8);
            FUN_06030d8a(0, 0, shift_amount, 13);
            col_offset += 8;
            loop_counter++;
        } while ((s16)compare_val <= (s16)loop_counter);
        row_offset += 8;
    }
}
