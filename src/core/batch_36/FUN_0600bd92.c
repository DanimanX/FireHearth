/* ROM 0x0600BD92 */
// @func 0x0600BD92 DECOMPILED
#include "sh2.h"

/* Interpolates a point (x0, y0) and pivot (cx, cy) toward (x1, y1) using
 * 16.16 fixed-point weights tx and ty via FUN_060b1b94, rotates the resulting
 * offset by angle using the sine table at 0x06056AF0, and writes rounded
 * 16-bit integer coordinates to *out_x and *out_y. */
extern s32 FUN_060b1b94(s32 a, s32 b);

#define SIN_TABLE ((const s32 *)0x06056AF0)

void FUN_0600bd92(s16 *out_x, s16 *out_y, s32 x0, s32 y0,
                  s32 x1, s32 y1, s32 cx, s32 cy,
                  s32 tx, s32 ty, u16 angle)
{
    s32 sin_a;
    s32 cos_a;
    s32 inv_tx;
    s32 inv_ty;
    s32 px;
    s32 py;
    s32 ox;
    s32 oy;
    s32 dx;
    s32 dy;
    s32 rx;
    s32 ry;

    sin_a = SIN_TABLE[(u32)angle >> 6];
    cos_a = SIN_TABLE[(u32)(u16)(0x4000U - angle) >> 6];

    inv_tx = 0x00010000 - tx;
    px = FUN_060b1b94(tx, x0) + FUN_060b1b94(x1, inv_tx);

    inv_ty = 0x00010000 - ty;
    py = FUN_060b1b94(ty, y0) + FUN_060b1b94(y1, inv_ty);

    ox = FUN_060b1b94(tx, cx) + FUN_060b1b94(x1, inv_tx);
    oy = FUN_060b1b94(ty, cy) + FUN_060b1b94(y1, inv_ty);

    dx = px - ox;
    dy = py - oy;

    rx = FUN_060b1b94(dx, cos_a) - FUN_060b1b94(dy, sin_a) + ox;
    ry = FUN_060b1b94(dx, sin_a) + FUN_060b1b94(dy, cos_a) + oy;

    *out_x = (s16)((u32)(rx + 0x00008000) >> 16);
    *out_y = (s16)((u32)(ry + 0x00008000) >> 16);
}
