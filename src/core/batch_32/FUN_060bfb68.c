/* ROM 0x060BFB68 */
// @func 0x060BFB68 DECOMPILED
#include "sh2.h"

extern void FUN_060bfaf2(u32 *dst, u32 *src, u32 count);

void FUN_060bfb68(u32 *arg_r4, u32 *arg_r5, u32 arg_r6, u32 arg_r7)
{
    u32 *saved_r4;
    u32 *saved_r5;
    u32 diff;
    u32 *src_base;
    u32 *dst_base;

    saved_r4 = arg_r4;
    saved_r5 = arg_r5;
    diff = arg_r6 - arg_r7;
    src_base = arg_r5;
    dst_base = arg_r4;

    FUN_060bfaf2((u32 *)arg_r7, (u32 *)arg_r7, diff);

    FUN_060bfaf2(src_base + (arg_r7 << 2), arg_r5, diff);

    FUN_060bfaf2(saved_r4 + (arg_r7 << 2), saved_r4, diff);
}
