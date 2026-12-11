/* Translation unit tu_060542c4 (0x060542C4..0x06054740) */
#include "sh2.h"

extern s32 FUN_060b1ba8(s32 a, s32 b);
extern u16 FUN_0600c34e(s32 tx, s32 ty, s32 ox, s32 oy);
extern void FUN_060b00b8(s32 z_val, s32 draw_mode, u32 color, const s16 *line, u32 gouraud_no);

#define G_MAP_GRID   (*(volatile u8 * volatile *)0x060A4808)
#define G_ATTR_TBLS  ((volatile u32 * volatile *)0x060A480C)
#define G_MAP_MODE   (*(volatile s16 *)0x060BFBD0)

/* @func 0x060542C4 DECOMPILED */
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

/* @func 0x0605449E DECOMPILED */
s32 FUN_0605449e(u8 *obj, u8 *target)
{
    s16 *off_tbl1;
    s16 *off_tbl2;
    u32 dir;
    s32 p1[2];
    s32 p2[2];
    u16 ang;
    s32 out_of_range;
    s32 diff;
    s32 *cam;
    s16 line[4];
    u32 color;

    off_tbl1 = (s16 *)0x0608381C;
    dir = (u32)(*(u8 *)(obj + 24) & 3U);

    p1[0] = *(s32 *)(obj + 28) + ((s32)off_tbl1[dir * 2] << 16);
    p1[1] = *(s32 *)(obj + 32) + ((s32)off_tbl1[dir * 2 + 1] << 16);
    p2[0] = *(s32 *)(target + 28);
    p2[1] = *(s32 *)(target + 32) + (s32)0xFFF80000;

    ang = FUN_0600c34e(p2[0], p2[1], p1[0], p1[1]);
    out_of_range = 1;

    switch (dir) {
    case 0:
        if ((ang > 0xE000U || ang < 0x2000U) &&
            *(s32 *)(target + 32) <= *(s32 *)(obj + 32)) {
            diff = *(s32 *)(target + 28) - *(s32 *)(obj + 28);
            if (diff < 0) {
                diff = -diff;
            }
            if (diff <= 0x00300000) {
                out_of_range = 0;
            }
        }
        break;

    case 1:
        if (ang > 0x6000U && ang < 0xA000U &&
            *(s32 *)(target + 32) >= *(s32 *)(obj + 32)) {
            diff = *(s32 *)(target + 28) - *(s32 *)(obj + 28);
            if (diff < 0) {
                diff = -diff;
            }
            if (diff <= 0x00300000) {
                out_of_range = 0;
            }
        }
        break;

    case 2:
        if (ang > 0x2000U && ang < 0x6000U &&
            *(s32 *)(target + 28) >= *(s32 *)(obj + 28)) {
            diff = *(s32 *)(target + 32) - *(s32 *)(obj + 32);
            if (diff < 0) {
                diff = -diff;
            }
            if (diff <= 0x00300000) {
                out_of_range = 0;
            }
        }
        break;

    case 3:
        if (ang > 0xA000U && ang < 0xE000U &&
            *(s32 *)(target + 28) <= *(s32 *)(obj + 28)) {
            diff = *(s32 *)(target + 32) - *(s32 *)(obj + 32);
            if (diff < 0) {
                diff = -diff;
            }
            if (diff <= 0x00300000) {
                out_of_range = 0;
            }
        }
        break;

    default:
        break;
    }

    if (out_of_range != 0) {
        return out_of_range;
    }

    off_tbl2 = (s16 *)0x0608382C;
    if ((*(u8 *)0x060A1453 & 1U) != 0) {
        cam = (s32 *)0x060A1458;
        dir = (u32)(*(u8 *)(obj + 24) & 3U);
        line[0] = (s16)(((*(s32 *)(obj + 28) - cam[0] + 0x00008000) >> 16) + off_tbl2[dir * 2]);
        line[1] = (s16)(((*(s32 *)(obj + 32) - cam[1] + 0x00008000) >> 16) + off_tbl2[dir * 2 + 1]);
        line[2] = (s16)((*(s32 *)(target + 28) - cam[0] + 0x00008000) >> 16);
        line[3] = (s16)((*(s32 *)(target + 32) - cam[1] + (s32)0xFFF88000) >> 16);

        color = ((((u32)(s32)*(s8 *)(obj + 0x86) << 4) & 0x03F0U) + 2U) | 0x4000U;
        FUN_060b00b8(959, 0x08C0, color, line, 0x0000FFFFU);
    }

    dir = (u32)(*(u8 *)(obj + 24) & 3U);
    p1[0] = *(s32 *)(obj + 28) + ((s32)off_tbl2[dir * 2] << 16);
    p1[1] = *(s32 *)(obj + 32) + ((s32)off_tbl2[dir * 2 + 1] << 16);

    return (s32)FUN_060542c4(p2, p1, (s16)*(s8 *)(obj + 96));
}
