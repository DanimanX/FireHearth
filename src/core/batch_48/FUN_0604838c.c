/* ROM 0x0604838C */
// @func 0x0604838C DECOMPILED
#include "sh2.h"

/* Resolves 2D AABB-vs-16x16-tile collision for an entity by sampling all four
 * bounding-box corners via FUN_0602ba5c, snapping the entity position (+0x1C,
 * +0x20) out of colliding tiles, reflecting velocity components (+0x28,
 * +0x2C), and recording the collision direction code at +0x18. Returns 1 on
 * collision, 0 if all four corners are clear. */
extern u32 FUN_0602ba5c(s16 x, s16 y, s32 layer);

s32 FUN_0604838c(u8 *ent)
{
    const s16 *bbox;
    s16 cx;
    s16 cy;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    s16 pen_left;
    s16 pen_right;
    s16 pen_top;
    s16 pen_bot;
    s32 snap_right;
    s32 snap_down;
    s32 snap_left;
    s32 snap_up;
    s32 layer;
    u32 mask;

    bbox = *(const s16 * const *)(ent + 104);
    cx = (s16)((u32)(*(s32 *)(ent + 28) + 0x8000) >> 16);
    cy = (s16)((u32)(*(s32 *)(ent + 32) + 0x8000) >> 16);

    x0 = (s16)(cx + bbox[0]);
    x1 = (s16)(x0 + bbox[1]);
    y0 = (s16)(cy + bbox[2]);
    y1 = (s16)(y0 + bbox[3]);

    pen_left  = (s16)(16 - (x0 & 15));
    pen_right = (s16)((x1 & 15) + 1);
    pen_top   = (s16)(16 - (y0 & 15));
    pen_bot   = (s16)((y1 & 15) + 1);

    snap_right = ((s32)cx + (s32)pen_left) << 16;
    snap_down  = ((s32)cy + (s32)pen_top) << 16;
    snap_left  = ((s32)cx - (s32)pen_right) << 16;
    snap_up    = ((s32)cy - (s32)pen_bot) << 16;

    layer = (s32)(s8)ent[96];
    mask = 0;
    if ((FUN_0602ba5c(x0, y0, layer) & 0xFF) != 0) {
        mask |= 1;
    }
    if ((FUN_0602ba5c(x1, y0, layer) & 0xFF) != 0) {
        mask |= 2;
    }
    if ((FUN_0602ba5c(x0, y1, layer) & 0xFF) != 0) {
        mask |= 4;
    }
    if ((FUN_0602ba5c(x1, y1, layer) & 0xFF) != 0) {
        mask |= 8;
    }

    switch (mask) {
    case 0:
        return 0;

    case 1:
        if (pen_left <= pen_top) {
            *(s32 *)(ent + 28) = snap_right;
            *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        }
        if (pen_left >= pen_top) {
            *(s32 *)(ent + 32) = snap_down;
            *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        }
        ent[24] = 7;
        return 1;

    case 2:
        if (pen_right <= pen_top) {
            *(s32 *)(ent + 28) = snap_left;
            *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        }
        if (pen_right >= pen_top) {
            *(s32 *)(ent + 32) = snap_down;
            *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        }
        ent[24] = 5;
        return 1;

    case 3:
        *(s32 *)(ent + 32) = snap_down;
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 1;
        return 1;

    case 4:
        if (pen_left <= pen_bot) {
            *(s32 *)(ent + 28) = snap_right;
            *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        }
        if (pen_left >= pen_bot) {
            *(s32 *)(ent + 32) = snap_up;
            *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        }
        ent[24] = 6;
        return 1;

    case 5:
        *(s32 *)(ent + 28) = snap_right;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        ent[24] = 2;
        return 1;

    case 7:
        *(s32 *)(ent + 28) = snap_right;
        *(s32 *)(ent + 32) = snap_down;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 7;
        return 1;

    case 8:
        if (pen_right <= pen_bot) {
            *(s32 *)(ent + 28) = snap_left;
            *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        }
        if (pen_right >= pen_bot) {
            *(s32 *)(ent + 32) = snap_up;
            *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        }
        ent[24] = 4;
        return 1;

    case 10:
        *(s32 *)(ent + 28) = snap_left;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        ent[24] = 3;
        return 1;

    case 11:
        *(s32 *)(ent + 28) = snap_left;
        *(s32 *)(ent + 32) = snap_down;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 5;
        return 1;

    case 12:
        *(s32 *)(ent + 32) = snap_up;
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 1;
        return 1;

    case 13:
        *(s32 *)(ent + 28) = snap_right;
        *(s32 *)(ent + 32) = snap_up;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 6;
        return 1;

    case 14:
        *(s32 *)(ent + 28) = snap_left;
        *(s32 *)(ent + 32) = snap_up;
        *(s32 *)(ent + 40) = -*(s32 *)(ent + 40);
        *(s32 *)(ent + 44) = -*(s32 *)(ent + 44);
        ent[24] = 4;
        return 1;

    case 6:
    case 9:
    default:
        return 1;
    }
}
