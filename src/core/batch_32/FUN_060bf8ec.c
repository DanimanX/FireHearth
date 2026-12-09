/* ROM 0x060BF8EC */
// @func 0x060BF8EC DECOMPILED
#include "sh2.h"

extern void FUN_060bfb2a(s32, s32, s32, s32);
extern void FUN_060bfb68(s32, s32, s32, s32);

void FUN_060bf8ec(s32 src_start, s32 src_end, s32 dst_start, s32 dst_end, s32 count, s32 stride)
{
    s32 src_aligned;
    s32 dst_aligned;
    s32 remaining;
    s32 chunk;

    src_aligned = src_start & 3;
    if (src_aligned != 0) {
        src_aligned = (src_start + 3) & -4;
        src_end = src_end & -4;
    }

    remaining = count;
    dst_aligned = dst_end >> 2;
    dst_aligned = dst_aligned >> 2;

    while (remaining > 0) {
        if (remaining >= src_aligned)
            chunk = src_aligned;
        else
            chunk = remaining;

        if ((chunk & 3) != 0) {
            FUN_060bfb2a(src_aligned, dst_aligned, dst_end, stride);
        } else {
            FUN_060bfb68(src_aligned >> 2, dst_aligned, dst_end, stride);
        }

        remaining -= chunk;
    }
}
