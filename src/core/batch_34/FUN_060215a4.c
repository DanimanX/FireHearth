/* ROM 0x060215A4 */
// @func 0x060215A4 DECOMPILED
#include "sh2.h"

/* Moves entity `ent` toward `target` (x, y) at `speed`.
 * If within 2*speed on both axes, snaps to target and returns 1.
 * Otherwise steps along the angle from FUN_0600c34e using the sine table at
 * 0x06056AF0 and fixed-point multiply FUN_060b1b94, updates the entity's
 * 8-way facing byte at ent+24 from 0x06058160, and returns 0. */
extern u16 FUN_0600c34e(s32 tx, s32 ty, s32 ex, s32 ey);
extern s32 FUN_060b1b94(s32 a, s32 b);

#define SIN_TABLE_06056AF0 ((const s32 *)0x06056AF0)
#define DIR_TABLE_06058160 ((const s8 *)0x06058160)

s32 FUN_060215a4(u8 *ent, const s32 *target, s32 speed)
{
    s32 tx;
    s32 ex;
    s32 dx;
    s32 dy;
    s32 thresh;
    u16 angle;
    u32 uangle;
    u32 cos_ang;
    s32 step_x;
    s32 step_y;
    s32 dir_idx;

    tx = target[0];
    ex = *(s32 *)(ent + 28);
    dx = tx - ex;
    if (dx < 0) {
        dx = ex - tx;
    }

    thresh = speed << 1;
    if (dx <= thresh) {
        dy = target[1] - *(s32 *)(ent + 32);
        if (dy < 0) {
            dy = *(s32 *)(ent + 32) - target[1];
        }
        if (dy <= thresh) {
            *(s32 *)(ent + 28) = tx;
            *(s32 *)(ent + 32) = target[1];
            return 1;
        }
    }

    angle = FUN_0600c34e(tx, target[1], ex, *(s32 *)(ent + 32));
    uangle = (u32)angle;

    step_x = FUN_060b1b94(SIN_TABLE_06056AF0[uangle >> 6], speed);
    *(s32 *)(ent + 28) += step_x;

    cos_ang = (u32)(u16)(0x4000 - angle);
    step_y = FUN_060b1b94(-SIN_TABLE_06056AF0[cos_ang >> 6], speed);
    *(s32 *)(ent + 32) += step_y;

    dir_idx = (s32)((uangle + 0x1000) & 0x0000E000) >> 13;
    *(s8 *)(ent + 24) = DIR_TABLE_06058160[dir_idx];

    return 0;
}
