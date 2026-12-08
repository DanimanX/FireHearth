/* ROM 0x0600CB56 */
// @func 0x0600CB56 DECOMPILED
#include "sh2.h"

/* Squared distance of a 16.16 delta pair, with 0x8000 half-way rounding:
 *   dx = (s16)((u32)(x1 - x0 + 0x8000) >> 16)    (pool 0x0600CBB4 = 0x8000,
 *                                                 `add r3,r6` / `shlr16` /
 *                                                 `exts.w`)
 *   dy = (s16)((u32)(y1 - y0 + 0x8000) >> 16)
 *   if (dx < 0) dx = -dx;  if (dy < 0) dy = -dy;  (`cmp/pz` + `neg`, with the
 *                                                 shift/multiply in the
 *                                                 `bt/s` delay slots)
 *   return dx * dx + dy * dy;                     (two `mul.l` through macl,
 *                                                 macl saved and restored)
 * x0/x1 arrive in r4/r6 and y0/y1 in r5/r7 (`sub r4,r6`, `sub r5,r7`). */
s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 dx = (s16)(((u32)(x1 - x0) + 0x8000u) >> 16);
    s32 dy = (s16)(((u32)(y1 - y0) + 0x8000u) >> 16);

    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;

    return (s32)((u32)dx * (u32)dx + (u32)dy * (u32)dy);
}
