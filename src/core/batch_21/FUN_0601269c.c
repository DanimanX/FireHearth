/* ROM 0x0601269C */
// @func 0x0601269C DECOMPILED
#include "sh2.h"

/* Recomputes the two 32-bit coordinates at +28 and +32 of the object at r4
 * from the 16-bit selector at +0xA6.
 *
 *   word 0x060126FE = 0x00EC   -> `mov.l @(r0,r14),r13`: r13 = obj->[0xEC]
 *   `add #20,r13`              -> the coordinate block starts at +0x14
 *   `add #8,r0` = 0x00F4       -> r5 = obj->[0xF4]   (first factor)
 *   `add #-78,r0` = 0x00A6     -> r4 = (u16) obj->[0xA6]
 *   pool 0x06012728 = 0x06056AF0 (32-bit table), pool 0x0601272C = 0x060B1B94
 *       (the `dmuls.l` fixed-point multiply whose high half is returned)
 *   extu.w / shlr2 x3 / shll2  -> index = ((u16)sel >> 6) * 4
 *   `mov.l @(r0,r4),r4` in the jsr delay slot loads table[index]
 *   result + block[2] (`mov.l @(8,r13),r2`) -> obj->[28]
 *
 * The second coordinate mirrors the first with word 0x0601270A = 0x00F8,
 * `add #-82,r0` = 0x00A6 again, word 0x0601270C = 0x4000: the selector is
 * negated and offset by 0x4000 before the same index computation, the table
 * entry is negated (`neg r4,r4` in the jsr delay slot), the factor is
 * obj->[0xF8], and the sum with block[3] goes to obj->[32].
 * r0 is not used as a return value. */
extern u32 FUN_060b1b94(s32 a, s32 b);

#define G_06056AF0 0x06056AF0u

void FUN_0601269c(u8 *obj)
{
    u8 *blk = *(u8 **)(obj + 0xEC) + 20;
    u32 index;
    u32 v;

    index = (((u32)*(vu16 *)(obj + 0xA6)) >> 6) << 2;
    v = FUN_060b1b94((s32)*(vu32 *)(G_06056AF0 + index),
                     (s32)*(vu32 *)(obj + 0xF4));
    *(vu32 *)(obj + 28) = v + *(vu32 *)(blk + 8);

    index = ((u32)(u16)(0x4000 - *(volatile s16 *)(obj + 0xA6)) >> 6) << 2;
    v = FUN_060b1b94(-(s32)*(vu32 *)(G_06056AF0 + index),
                     (s32)*(vu32 *)(obj + 0xF8));
    *(vu32 *)(obj + 32) = v + *(vu32 *)(blk + 12);
}
