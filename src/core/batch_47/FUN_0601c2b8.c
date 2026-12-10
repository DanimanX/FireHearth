/* ROM 0x0601C2B8 */
// @func 0x0601C2B8 DECOMPILED
#include "sh2.h"

/* Resolves 2D AABB overlap between box A and box B, updating obj->x (+28) and obj->y (+32). */
s32 FUN_0601c2b8(u8 *obj, s16 pos_x, s16 pos_y,
                 s16 a_x0, s16 a_y0, s16 a_x1, s16 a_y1,
                 s16 b_x0, s16 b_y0, s16 b_x1, s16 b_y1)
{
    s16 dx_l;
    s16 dx_r;
    s16 dy_t;
    s16 dy_b;
    s16 mask;
    s32 x_right;
    s32 x_left;
    s32 y_bottom;
    s32 y_top;

    if (a_x1 < b_x0 || b_x1 < a_x0 || a_y1 < b_y0 || b_y1 < a_y0) {
        return 0;
    }

    dx_l = -1;
    dx_r = -1;
    dy_t = -1;
    dy_b = -1;

    if (b_x0 <= a_x0) {
        dx_l = (s16)(b_x1 - a_x0);
    }
    if (a_x1 <= b_x1) {
        dx_r = (s16)(a_x1 - b_x0);
    }
    if (b_y0 <= a_y0) {
        dy_t = (s16)(b_y1 - a_y0);
    }
    if (a_y1 <= b_y1) {
        dy_b = (s16)(a_y1 - b_y0);
    }

    mask = 0;
    if (dx_r > 0 && dy_t > 0) {
        mask |= 2;
    }
    if (dx_l > 0 && dy_b > 0) {
        mask |= 4;
    }
    if (dx_r > 0 && dy_b > 0) {
        mask |= 8;
    }
    if (dx_l > 0 && dy_t > 0) {
        mask |= 1;
    }

    if (dx_l == -1 && dx_r == -1) {
        if (dy_b > 0) {
            mask |= 12;
        }
        if (dy_t > 0) {
            mask |= 3;
        }
    }

    if (dy_t == -1 && dy_b == -1) {
        if (dx_r > 0) {
            mask |= 10;
        }
        if (dx_l > 0) {
            mask |= 5;
        }
    }

    x_right  = ((s32)pos_x + (s32)dx_l) << 16;
    x_left   = ((s32)pos_x - (s32)dx_r) << 16;
    y_bottom = ((s32)pos_y + (s32)dy_t) << 16;
    y_top    = ((s32)pos_y - (s32)dy_b) << 16;

    switch (mask) {
    case 0:
        return 0;
    case 1:
        if (dx_l <= dy_t) {
            *(volatile s32 *)(obj + 28) = x_right;
        }
        if (dx_l >= dy_t) {
            *(volatile s32 *)(obj + 32) = y_bottom;
        }
        break;
    case 2:
        if (dx_r <= dy_t) {
            *(volatile s32 *)(obj + 28) = x_left;
        }
        if (dx_r >= dy_t) {
            *(volatile s32 *)(obj + 32) = y_bottom;
        }
        break;
    case 3:
        *(volatile s32 *)(obj + 32) = y_bottom;
        break;
    case 4:
        if (dx_l <= dy_b) {
            *(volatile s32 *)(obj + 28) = x_right;
        }
        if (dx_l >= dy_b) {
            *(volatile s32 *)(obj + 32) = y_top;
        }
        break;
    case 5:
        *(volatile s32 *)(obj + 28) = x_right;
        break;
    case 6:
        break;
    case 7:
        *(volatile s32 *)(obj + 28) = x_right;
        *(volatile s32 *)(obj + 32) = y_bottom;
        break;
    case 8:
        if (dx_r <= dy_b) {
            *(volatile s32 *)(obj + 28) = x_left;
        }
        if (dx_r >= dy_b) {
            *(volatile s32 *)(obj + 32) = y_top;
        }
        break;
    case 9:
        break;
    case 10:
        *(volatile s32 *)(obj + 28) = x_left;
        break;
    case 11:
        *(volatile s32 *)(obj + 28) = x_left;
        *(volatile s32 *)(obj + 32) = y_bottom;
        break;
    case 12:
        *(volatile s32 *)(obj + 32) = y_top;
        break;
    case 13:
        *(volatile s32 *)(obj + 28) = x_right;
        *(volatile s32 *)(obj + 32) = y_top;
        break;
    case 14:
        *(volatile s32 *)(obj + 28) = x_left;
        *(volatile s32 *)(obj + 32) = y_top;
        break;
    default:
        break;
    }

    return 1;
}
