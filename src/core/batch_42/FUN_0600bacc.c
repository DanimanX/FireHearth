/* ROM 0x0600BACC */
// @func 0x0600BACC DECOMPILED
#include "sh2.h"

extern s32 FUN_0600c05c(u32 obj);
extern void FUN_0600b500(s16 *info, u32 obj, u32 ofs, s16 a4);
extern s32 FUN_0600ad84(s32 id);
extern s32 FUN_0600ada4(s32 id);
extern s32 FUN_060b1b94(s32 a, s32 b);
extern void FUN_0600bd92(s16 *out_x, s16 *out_y, s32 vx, s32 vy,
                         s32 piv_x, s32 piv_y, s32 rot_x, s32 rot_y,
                         s32 scale_x, s32 scale_y, s16 angle);
extern s32 FUN_0600beec(s16 *pts);
extern s32 FUN_0600be9c(s16 x0, s16 y0, s16 x2, s16 y2);
extern void FUN_060b0940(s32 prio, s16 a1, s16 a2, s16 a3, s32 id, s16 *pts, u32 color);

/* Transforms a sprite's four corners with camera zoom, flip, scale, and
 * rotation via FUN_0600bd92, performs visibility culling, and submits a
 * distorted sprite command to FUN_060b0940 if visible and not hidden. */
s32 FUN_0600bacc(u32 obj, u32 ofs, s32 base_x, s32 base_y, s16 a4)
{
    s16 info[4];
    s16 pts[8];
    s32 draw_prio;
    s32 id;
    s32 ox_fp;
    s32 oy_fp;
    s32 w_fp;
    s32 h_fp;
    u32 cam;
    s32 cx;
    s32 cy;
    s32 sx;
    s32 sy;
    s8 flip;
    s32 x0_fp;
    s32 x1_fp;
    s32 y0_fp;
    s32 y1_fp;
    s32 piv_x;
    s32 piv_y;
    s32 rot_x;
    s32 rot_y;
    s32 scale_x;
    s32 scale_y;
    s16 angle;
    s32 vis;

    draw_prio = FUN_0600c05c(obj);
    FUN_0600b500(info, obj, ofs, a4);

    id = (s32)info[3];
    ox_fp = (s32)*(s16 *)(ofs + 0) << 16;
    oy_fp = (s32)*(s16 *)(ofs + 2) << 16;
    w_fp = (s32)(u16)FUN_0600ad84(id) << 16;
    h_fp = (s32)(u16)FUN_0600ada4(id) << 16;

    cam = 0x060A1434;
    if (*(s32 *)(cam + 8) != 0) {
        cx = *(s32 *)(cam + 0) - *(s32 *)0x060A1458;
        sx = *(s32 *)(cam + 8);
        if (sx == 0) {
            sx = 0x00010000;
        }
        ox_fp = FUN_060b1b94(ox_fp, sx);
        w_fp = FUN_060b1b94(w_fp, sx);
        base_x = cx + FUN_060b1b94(sx, base_x - cx);
    }

    if (*(s32 *)(cam + 12) != 0) {
        cy = *(s32 *)(cam + 4) - *(s32 *)0x060A145C;
        sy = *(s32 *)(cam + 12);
        if (sy == 0) {
            sy = 0x00010000;
        }
        oy_fp = FUN_060b1b94(oy_fp, sy);
        h_fp = FUN_060b1b94(h_fp, sy);
        base_y = cy + FUN_060b1b94(sy, base_y - cy);
    }

    flip = *(s8 *)(obj + 140);
    if ((flip & 1) == 0) {
        x0_fp = ox_fp + base_x;
    } else {
        x0_fp = base_x - ox_fp - w_fp;
    }
    x1_fp = x0_fp + w_fp;

    if ((flip & 2) == 0) {
        y0_fp = oy_fp + base_y;
        y1_fp = y0_fp + h_fp;
    } else {
        y0_fp = base_y - oy_fp - h_fp;
        y1_fp = y0_fp + h_fp;
    }

    piv_x = ((s32)*(s16 *)(obj + 152) << 16) + base_x;
    piv_y = ((s32)*(s16 *)(obj + 154) << 16) + base_y;
    rot_x = ((s32)*(s16 *)(obj + 148) << 16) + base_x;
    rot_y = ((s32)*(s16 *)(obj + 150) << 16) + base_y;

    scale_x = *(s32 *)(obj + 156);
    if (scale_x == 0) {
        scale_x = 0x00010000;
    }
    scale_y = *(s32 *)(obj + 160);
    if (scale_y == 0) {
        scale_y = 0x00010000;
    }
    angle = *(s16 *)(obj + 146);

    FUN_0600bd92(&pts[0], &pts[1], x0_fp, y0_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, angle);
    FUN_0600bd92(&pts[2], &pts[3], x1_fp, y0_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, angle);
    FUN_0600bd92(&pts[4], &pts[5], x1_fp, y1_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, angle);
    FUN_0600bd92(&pts[6], &pts[7], x0_fp, y1_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, angle);

    if ((u16)angle != 0) {
        vis = FUN_0600beec(pts);
    } else {
        vis = FUN_0600be9c(pts[0], pts[1], pts[4], pts[5]);
    }

    if (vis != 0 && (*(u16 *)(obj + 110) & 4) == 0) {
        FUN_060b0940(draw_prio, info[0], info[1], info[2], (s32)info[3], pts, 0x0000FFFF);
        *(s16 *)0x060A1444 = (s16)(*(s16 *)0x060A1444 + 1);
    }

    return vis;
}
