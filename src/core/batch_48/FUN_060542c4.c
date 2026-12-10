/* ROM 0x060542C4 */
// @func 0x060542C4 DECOMPILED
#include "sh2.h"

/* Performs a 2D DDA tile-grid raycast from p0 to p1 on the collision layer
 * specified by `layer`. Steps along the dominant axis in 16-unit tiles
 * (0x00100000 in 16.16 fixed point) using FUN_060b1ba8 for fixed-point
 * division, returning the first non-zero low-byte tile attribute (attr & 0xFF)
 * encountered, or 0 if the path is clear. */
extern s32 FUN_060b1ba8(s32 a, s32 b);

#define G_MAP_GRID   (*(volatile u8 * volatile *)0x060A4808)
#define G_ATTR_TBLS  ((volatile u32 * volatile *)0x060A480C)
#define G_MAP_MODE   (*(volatile s16 *)0x060BFBD0)

u32 FUN_060542c4(const s32 *p1, const s32 *p0, s16 layer)
{
    volatile u8 *grid;
    volatile u32 *attr_tbl;
    s32 stride;
    s32 dx;
    s32 dy;
    s32 abs_dx;
    s32 abs_dy;
    s32 step_ptr;
    s32 tmp;
    s32 count;
    s32 coord;
    s32 tile_idx;
    u32 attr;

    grid = G_MAP_GRID;
    attr_tbl = G_ATTR_TBLS[(s32)layer];

    stride = 0;
    switch (G_MAP_MODE) {
    case 0:
        stride = 128;
        break;
    case 1:
        stride = 256;
        break;
    case 2:
        stride = 64;
        break;
    default:
        break;
    }

    dx = p1[0] - p0[0];
    dy = p1[1] - p0[1];
    abs_dx = (dx >= 0) ? dx : -dx;
    abs_dy = (dy >= 0) ? dy : -dy;

    if (abs_dx < abs_dy) {
        step_ptr = (dy < 0) ? -stride : stride;
        tmp = FUN_060b1ba8(abs_dy, 0x00100000);
        count = (s32)(s16)((u32)tmp >> 16);
        if (count != 0) {
            dx = FUN_060b1ba8(dx, tmp);
        }

        tile_idx = (s32)(s16)((u32)(p0[1] + 0x8000) >> 16);
        count++;
        if (tile_idx < 0) {
            tile_idx += 15;
        }
        grid += (tile_idx >> 4) * stride;
        coord = p0[0] + 0x8000;

        while (count != 0) {
            tile_idx = (s32)(s16)((u32)coord >> 16);
            if (tile_idx < 0) {
                tile_idx += 15;
            }
            attr = attr_tbl[(u32)grid[tile_idx >> 4]] & 0x00FF;
            if (attr != 0) {
                return attr;
            }
            coord += dx;
            grid += step_ptr;
            count--;
        }
    } else {
        step_ptr = (dx < 0) ? -1 : 1;
        tmp = FUN_060b1ba8(abs_dx, 0x00100000);
        count = (s32)(s16)((u32)tmp >> 16);
        if (count != 0) {
            dy = FUN_060b1ba8(dy, tmp);
        }

        tile_idx = (s32)(s16)((u32)(p0[0] + 0x8000) >> 16);
        count++;
        if (tile_idx < 0) {
            tile_idx += 15;
        }
        grid += (tile_idx >> 4);
        coord = p0[1] + 0x8000;

        while (count != 0) {
            tile_idx = (s32)(s16)((u32)coord >> 16);
            if (tile_idx < 0) {
                tile_idx += 15;
            }
            attr = attr_tbl[(u32)grid[(tile_idx >> 4) * stride]] & 0x00FF;
            if (attr != 0) {
                return attr;
            }
            coord += dy;
            grid += step_ptr;
            count--;
        }
    }

    return 0;
}
