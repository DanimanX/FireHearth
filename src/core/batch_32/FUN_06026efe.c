/* ROM 0x06026EFE */
// @func 0x06026EFE DECOMPILED
#include "sh2.h"

extern void FUN_06026dac(u32 *dest, u32 *src, u32 count);

void FUN_06026efe(u32 *base)
{
    u32 accumulator;
    u32 loop_index;
    u32 *src_base_a;
    u32 *dst_base_a;
    u32 *src_base_b;
    u32 *dst_base_b;
    u32 *src_ptr;
    u32 *dst_ptr;
    s32 i;

    accumulator = 0;
    src_base_a = (u32 *)0x0609BF1C;
    dst_base_a = (u32 *)0x0609BF30;

    for (i = 0; i < 4; i++) {
        src_ptr = src_base_a + i;
        FUN_06026dac(base, src_ptr, 4);

        dst_ptr = dst_base_a + i;
        dst_ptr[0] = accumulator;

        accumulator = accumulator + src_ptr[0];

        dst_ptr = dst_base_a + i;
        dst_ptr[1] = accumulator;

        accumulator = accumulator + src_ptr[0];
    }

    loop_index = 0;
    src_base_b = (u32 *)0x0609BF44;
    dst_base_b = (u32 *)0x0609BF50;

    for (i = 0; i < 3; i++) {
        src_ptr = src_base_b + i;
        FUN_06026dac(base, src_ptr, 4);

        dst_ptr = dst_base_b + i;
        dst_ptr[0] = accumulator;

        accumulator = accumulator + src_ptr[0];

        dst_ptr = dst_base_b + i;
        dst_ptr[1] = accumulator;

        accumulator = accumulator + src_ptr[0];

        src_ptr = src_base_b + i;
        FUN_06026dac(base, src_ptr, 4);

        dst_ptr = dst_base_b + i;
        dst_ptr[2] = accumulator;

        accumulator = accumulator + src_ptr[0];
    }
}
