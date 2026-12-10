/* ROM 0x06013C5C */
// @func 0x06013C5C DECOMPILED
#include "sh2.h"

#define G_0605A6E4 (*(u8 *)0x0605A6E4)

extern u32 FUN_0601959e(u32);
extern u32 FUN_0600fd0a(u32);

void FUN_06013c5c(s8 arg_byte)
{
    s32 sign_extended = arg_byte;
    s32 loop_counter;
    u32 *base_ptr;
    u32 *current_ptr;
    u32 *limit_ptr;
    s32 byte_value;
    s32 direction;
    s32 sign_flag;

    if (sign_extended == -1) {
        goto done;
    }

    loop_counter = 0;
    do {
        FUN_0601959e(loop_counter);
        loop_counter = loop_counter + 1;
        FUN_0601959e(loop_counter);
        loop_counter = loop_counter + 1;
        FUN_0601959e(loop_counter);
        loop_counter = loop_counter + 1;
    } while (loop_counter < 3);

    base_ptr = (u32 *)&G_0605A6E4;
    current_ptr = base_ptr;
    limit_ptr = base_ptr + 18;

    do {
        if (sign_extended == -1) {
            sign_flag = -1;
            byte_value = *(s8 *)(base_ptr + 2);
            direction = 1;
        } else {
            sign_flag = -sign_extended;
            byte_value = *(s8 *)(base_ptr + 2);
            direction = sign_extended;
        }
        FUN_0600fd0a(byte_value);
        current_ptr = current_ptr + 6;
        base_ptr = base_ptr + 6;
    } while (current_ptr < limit_ptr);

done:
    ;
}
