/* ROM 0x06013824 */
// @func 0x06013824 DECOMPILED
#include "sh2.h"

/* Advances a 16-bit phase accumulator at obj+0xA6 by the value at obj+0x112,
 * then refreshes the two derived position words of the object from the
 * 16.16 table at 0x06056AF0.
 *
 * Evidence (mov.w literals read from the image: 0x0601388A = 0x00A6,
 * 0x06013892 = 0x00F4, 0x06013894 = 0x4000, 0x06013896 = 0x00F8):
 *   r0 = 0xA6; `mov.w @(r0,r14),r2` + `add #108,r3` / `add r14,r3` /
 *   `mov.w @r3,r3` (offset 0x112) and `mov.w r2,@(r0,r14)` -> the add.
 *   `add #86,r0` (0xA6+86 = 0xFC) / `mov.l @(r0,r14),r5` is the multiplier
 *   for the fixed-point helper: pool 0x060138C4 = 0x060B1B94 is
 *   `dmuls.l r4,r5` + `xtrct`, so it reads r4 and r5.
 *   The table index is `extu.w` + `shlr2`x3 + `shll2` on the accumulator,
 *   i.e. (phase >> 6) * 4, and the entry is `mov.l @(r0,r4),r4` with
 *   pool 0x060138C0 = 0x06056AF0.
 *   `mov.w 0x6013892` = 0xF4 re-reads *(u32*)(obj+0xF4) and adds it to the
 *   helper result, stored at obj+28.
 *   obj+32 += obj+44 (`mov.l @(44,r14)`).
 *   The second table index is built from `neg r1` + 0x4000 + `extu.w`, and
 *   the result is negated into obj+0xF8 (`mov.w 0x6013896` = 0xF8).
 *   r0 holds 0xF8 at the `rts`, which is the offset register, so the routine
 *   returns nothing. */
extern u32 FUN_060b1b94(u32 a, u32 b);

#define G_06056AF0 0x06056AF0u

void FUN_06013824(u8 *obj)
{
    s32 phase = *(s16 *)(obj + 0x00A6);
    u32 idx;

    phase += *(s16 *)(obj + 0x0112);
    *(u16 *)(obj + 0x00A6) = (u16)phase;

    idx = ((u32)(u16)phase >> 6) << 2;
    *(u32 *)(obj + 28) = FUN_060b1b94(sh2_rd32(G_06056AF0 + idx),
                                      sh2_rd32((u32)obj + 0x00FC))
                       + sh2_rd32((u32)obj + 0x00F4);

    *(u32 *)(obj + 32) = sh2_rd32((u32)obj + 32) + sh2_rd32((u32)obj + 44);

    idx = ((u32)(u16)(0x4000 - phase) >> 6) << 2;
    *(u32 *)(obj + 0x00F8) = 0u - sh2_rd32(G_06056AF0 + idx);
}
