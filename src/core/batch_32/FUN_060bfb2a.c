/* ROM 0x060BFB2A */
// @func 0x060BFB2A DECOMPILED
#include "sh2.h"

extern void FUN_060bfabe(u32 *dst, u32 *src, u32 count);

void FUN_060bfb2a(u32 *dest, u32 *src, u32 src_step, u32 count, u32 dest_step)
{
    u32 remaining;

    remaining = count - src_step;

    FUN_060bfabe(dest, src, remaining);
    FUN_060bfabe(dest + dest_step, src + src_step, remaining);
    FUN_060bfabe(dest + dest_step, src + dest_step, remaining);
}
