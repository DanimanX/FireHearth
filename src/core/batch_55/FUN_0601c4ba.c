/* ROM 0x0601C4BA */
// @func 0x0601C4BA DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern u32 FUN_0602ba5c(s32 x, s32 y, s32 layer);
extern s32 FUN_06017a20(s32 tile_id);
extern void FUN_0601bb9e(u32 obj);
extern void FUN_0601bbb8(u32 obj);
extern void FUN_0601bbe8(u32 obj);
extern void FUN_0601bbfe(u32 obj);

/* Performs 2D tilemap/wall and diagonal-slope collision resolution for entity
 * `obj` using hitbox `box` (x_off, width, y_off, height) and `mode`. Samples
 * 6 map points (4 corners + top/bottom midpoints) via FUN_0602ba5c, resolves
 * penetration by updating fixed-point position at obj+28 (X) and obj+32 (Y),
 * updates sliding direction/flag at obj+24 and obj+284, and returns 1 if
 * blocked or 0 if clear. */
s32 FUN_0601c4ba(u32 obj, const s16 *box, s32 mode)
{
    s16 ox0;
    s16 ox1;
    s16 oy0;
    s16 oy1;
    s16 pos_x;
    s16 pos_y;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    s32 x_mid;
    s16 pen_left;
    s16 pen_right;
    s16 pen_top;
    s16 pen_bot;
    u32 t_tl;
    u32 t_tr;
    u32 t_bl;
    u32 t_br;
    u32 t_tc;
    u32 t_bc;
    u8 c_tl;
    u8 c_tr;
    u8 c_bl;
    u8 c_br;
    u8 c_tc;
    u8 c_bc;
    u8 s_tl;
    u8 s_tr;
    u8 s_bl;
    u8 s_br;
    u8 s_tc;
    u8 s_bc;
    u32 z_tl;
    u32 z_tr;
    u32 z_bl;
    u32 z_br;
    u32 z_tc;
    u32 z_bc;
    u32 mask;
    s32 push_right_x;
    s32 push_left_x;
    s32 push_down_y;
    s32 push_up_y;
    const s8 *slope_tbl;
    const s8 *row_top;
    const s8 *row_bot;
    s32 layer;
    s32 d;
    u8 dir;

    if (((*(u16 *)(obj + 0x80)) & 0x40U) && mode != 14) {
        ox0 = (s16)(((u32)(FUN_060b1b94((s32)box[0] << 16, *(s32 *)(obj + 0xB0)) + 0x8000)) >> 16);
        oy0 = (s16)(((u32)(FUN_060b1b94((s32)box[2] << 16, *(s32 *)(obj + 0xB4)) + 0x8000)) >> 16);
        ox1 = (s16)(((u32)(FUN_060b1b94((s32)box[1] << 16, *(s32 *)(obj + 0xB0)) + 0x8000)) >> 16);
        oy1 = (s16)(((u32)(FUN_060b1b94((s32)box[3] << 16, *(s32 *)(obj + 0xB4)) + 0x8000)) >> 16);
    } else {
        ox0 = box[0];
        oy0 = box[2];
        ox1 = box[1];
        oy1 = box[3];
    }

    pos_x = (s16)(((u32)(*(s32 *)(obj + 28) + 0x8000)) >> 16);
    pos_y = (s16)(((u32)(*(s32 *)(obj + 32) + 0x8000)) >> 16);

    x0 = (s16)(pos_x + ox0);
    x1 = (s16)(x0 + ox1);
    y0 = (s16)(pos_y + oy0);
    y1 = (s16)(y0 + oy1);
    x_mid = ((s32)x0 + (s32)x1) / 2;

    pen_left = (s16)(16 - (x0 & 15));
    pen_right = (s16)((x1 & 15) + 1);
    pen_top = (s16)(16 - (y0 & 15));
    pen_bot = (s16)((y1 & 15) + 1);

    layer = (s32)(*(s8 *)(obj + 96));
    t_tl = FUN_0602ba5c((s32)x0, (s32)y0, layer);
    t_tr = FUN_0602ba5c((s32)x1, (s32)y0, layer);
    t_bl = FUN_0602ba5c((s32)x0, (s32)y1, layer);
    t_br = FUN_0602ba5c((s32)x1, (s32)y1, layer);
    t_tc = FUN_0602ba5c(x_mid, (s32)y0, layer);
    t_bc = FUN_0602ba5c(x_mid, (s32)y1, layer);

    if (*(s16 *)(obj + 92) == 1) {
        u32 *dbg = (u32 *)0x0609AB14;
        dbg[0] = t_tl;
        dbg[2] = t_tr;
        dbg[3] = t_bl;
        dbg[5] = t_br;
        dbg[1] = t_tc;
        dbg[4] = t_bc;
    }

    c_tl = (u8)(t_tl & 0x7FUL);
    c_tr = (u8)(t_tr & 0x7FUL);
    c_bl = (u8)(t_bl & 0x7FUL);
    c_br = (u8)(t_br & 0x7FUL);
    c_tc = (u8)(t_tc & 0x7FUL);
    c_bc = (u8)(t_bc & 0x7FUL);

    if (*(s16 *)(obj + 92) == 256) {
        s8 idx = (s8)((*(s8 *)(obj + 251)) * 10);
        if (((*(s8 *)(0x060BFC4F + (s32)idx)) & 1) == 0) {
            if (FUN_06017a20((s32)c_tl) != 0) {
                c_tl = 127;
            }
            if (FUN_06017a20((s32)c_tr) != 0) {
                c_tr = 127;
            }
            if (FUN_06017a20((s32)c_bl) != 0) {
                c_bl = 127;
            }
            if (FUN_06017a20((s32)c_br) != 0) {
                c_br = 127;
            }
            if (FUN_06017a20((s32)c_tc) != 0) {
                c_tc = 127;
            }
            if (FUN_06017a20((s32)c_bc) != 0) {
                c_bc = 127;
            }
        }
    }

    s_tl = (u8)((t_tl >> 8) & 0x0FUL);
    s_tr = (u8)((t_tr >> 8) & 0x0FUL);
    s_bl = (u8)((t_bl >> 8) & 0x0FUL);
    s_br = (u8)((t_br >> 8) & 0x0FUL);
    s_tc = (u8)((t_tc >> 8) & 0x0FUL);
    s_bc = (u8)((t_bc >> 8) & 0x0FUL);

    if (mode == 14) {
        z_tl = (t_tl >> 20) & 3UL;
        z_tr = (t_tr >> 20) & 3UL;
        z_bl = (t_bl >> 20) & 3UL;
        z_br = (t_br >> 20) & 3UL;
        z_tc = (t_tc >> 20) & 3UL;
        z_bc = (t_bc >> 20) & 3UL;

        if (*(u8 *)0x0609AB04 != 0) {
            if (z_tl != 3 && c_tl == 0) {
                c_tl |= 127;
            }
            if (z_tr != 3 && c_tr == 0) {
                c_tr |= 127;
            }
            if (z_bl != 3 && c_bl == 0) {
                c_bl |= 127;
            }
            if (z_br != 3 && c_br == 0) {
                c_br |= 127;
            }
            if (z_tc != 3 && c_tc == 0) {
                c_tc |= 127;
            }
            if (z_bc != 3 && c_bc == 0) {
                c_bc |= 127;
            }
        } else {
            if ((z_tl & z_tr & z_bl & z_br & z_tc & z_bc) == 3) {
                *(u8 *)0x0609AB04 = 1;
            }
        }
    }

    mask = (u32)((c_tl == 127) ? 1 : 0) |
           (u32)((c_tr == 127) ? 2 : 0) |
           (u32)((c_bl == 127) ? 4 : 0) |
           (u32)((c_br == 127) ? 8 : 0);

    push_right_x = ((s32)pos_x + (s32)pen_left) << 16;
    push_down_y = ((s32)pos_y + (s32)pen_top) << 16;
    push_left_x = ((s32)pos_x - (s32)pen_right) << 16;

    if (c_tc == 127 && s_tc == 0) {
        if (mask == 0 || mask == 1 || mask == 2) {
            *(s32 *)(obj + 32) = push_down_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
        if (mask == 5) {
            *(s32 *)(obj + 28) = push_right_x;
            *(s32 *)(obj + 32) = push_down_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
        if (mask == 10) {
            *(s32 *)(obj + 28) = push_left_x;
            *(s32 *)(obj + 32) = push_down_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
    }

    push_up_y = ((s32)pos_y - (s32)pen_bot) << 16;

    if (c_bc == 127 && s_bc == 0) {
        if (mask == 0 || mask == 4 || mask == 8) {
            *(s32 *)(obj + 32) = push_up_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
        if (mask == 5) {
            *(s32 *)(obj + 28) = push_right_x;
            *(s32 *)(obj + 32) = push_up_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
        if (mask == 10) {
            *(s32 *)(obj + 28) = push_left_x;
            *(s32 *)(obj + 32) = push_up_y;
            *(u8 *)(obj + 284) = 0;
            return 1;
        }
    }

    slope_tbl = (const s8 *)0x0605DC84;
    row_bot = slope_tbl + (((s32)pen_bot - 1) << 4);
    row_top = slope_tbl + (((s32)pen_top - 1) << 4);

    switch (mask) {
    case 0:
        *(u8 *)(obj + 284) = 0;
        return 0;

    case 1:
    L_case1:
        switch (s_tl) {
        case 0:
        case 2:
        case 3:
        case 4:
            if (pen_left <= pen_top) {
                *(s32 *)(obj + 28) = push_right_x;
            }
            if (pen_left >= pen_top) {
                *(s32 *)(obj + 32) = push_down_y;
            }
            FUN_0601bb9e(obj);
            if (s_bl == 0) {
                return 1;
            }
            break;
        case 1:
            d = (s32)row_top[pen_left - 1];
            *(s32 *)(obj + 28) = ((s32)pos_x + (d >> 1)) << 16;
            *(s32 *)(obj + 32) = ((s32)pos_y + (d >> 1)) << 16;
            break;
        default:
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 5 || dir == 3) && *(s32 *)(obj + 40) < 0) {
            *(u8 *)(obj + 24) = 5;
            *(u8 *)(obj + 284) = 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 6 || dir == 0) && *(s32 *)(obj + 44) < 0) {
            *(u8 *)(obj + 24) = 6;
            *(u8 *)(obj + 284) = 1;
        }
        return 1;

    case 2:
    L_case2:
        switch (s_tr) {
        case 0:
        case 1:
        case 2:
        case 4:
            if (pen_right <= pen_top) {
                *(s32 *)(obj + 28) = push_left_x;
            }
            if (pen_right >= pen_top) {
                *(s32 *)(obj + 32) = push_down_y;
            }
            FUN_0601bbb8(obj);
            if (s_br == 0) {
                return 1;
            }
            break;
        case 3:
            d = (s32)row_top[pen_right - 1];
            *(s32 *)(obj + 28) = ((s32)pos_x - (d >> 1)) << 16;
            *(s32 *)(obj + 32) = ((s32)pos_y + (d >> 1)) << 16;
            break;
        default:
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 7 || dir == 2) && *(s32 *)(obj + 40) > 0) {
            *(u8 *)(obj + 24) = 7;
            *(u8 *)(obj + 284) = 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 4 || dir == 0) && *(s32 *)(obj + 44) < 0) {
            *(u8 *)(obj + 24) = 4;
            *(u8 *)(obj + 284) = 1;
        }
        return 1;

    case 3:
        *(s32 *)(obj + 32) = push_down_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 4:
    L_case4:
        switch (s_bl) {
        case 0:
        case 1:
        case 3:
        case 4:
            if (pen_left <= pen_bot) {
                *(s32 *)(obj + 28) = push_right_x;
            }
            if (pen_left >= pen_bot) {
                *(s32 *)(obj + 32) = push_up_y;
            }
            FUN_0601bbe8(obj);
            if (s_tl == 0) {
                return 1;
            }
            break;
        case 2:
            d = (s32)row_bot[pen_left - 1];
            *(s32 *)(obj + 28) = ((s32)pos_x + (d >> 1)) << 16;
            *(s32 *)(obj + 32) = ((s32)pos_y - (d >> 1)) << 16;
            break;
        default:
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 4 || dir == 3) && *(s32 *)(obj + 40) < 0) {
            *(u8 *)(obj + 24) = 4;
            *(u8 *)(obj + 284) = 1;
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 7 || dir == 1) && *(s32 *)(obj + 44) > 0) {
            *(u8 *)(obj + 24) = 7;
            *(u8 *)(obj + 284) = 1;
            return 1;
        }
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 5:
        if (s_tl == 1 && s_bl == 1) {
            goto L_case1;
        }
        if (s_tl == 2 && s_bl == 2) {
            goto L_case4;
        }
        if (s_tl == 0 && s_bl == 1) {
            goto L_case1;
        }
        if (s_tl == 2 && s_bl == 0) {
            goto L_case4;
        }
        *(s32 *)(obj + 28) = push_right_x;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 6:
        return 1;

    case 7:
        *(s32 *)(obj + 28) = push_right_x;
        *(s32 *)(obj + 32) = push_down_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 8:
    L_case8:
        switch (s_br) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (pen_right <= pen_bot) {
                *(s32 *)(obj + 28) = push_left_x;
            }
            if (pen_right >= pen_bot) {
                *(s32 *)(obj + 32) = push_up_y;
            }
            FUN_0601bbfe(obj);
            if (s_tr == 0) {
                *(u8 *)(obj + 284) = 0;
                return 1;
            }
            break;
        case 4:
            d = (s32)row_bot[pen_right - 1];
            *(s32 *)(obj + 28) = ((s32)pos_x - (d >> 1)) << 16;
            *(s32 *)(obj + 32) = ((s32)pos_y - (d >> 1)) << 16;
            break;
        default:
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 6 || dir == 2) && *(s32 *)(obj + 40) > 0) {
            *(u8 *)(obj + 24) = 6;
            *(u8 *)(obj + 284) = 1;
            return 1;
        }
        dir = *(u8 *)(obj + 24);
        if ((dir == 5 || dir == 1) && *(s32 *)(obj + 44) > 0) {
            *(u8 *)(obj + 24) = 5;
            *(u8 *)(obj + 284) = 1;
            return 1;
        }
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 9:
        return 1;

    case 10:
        if (s_tr == 3 && s_br == 3) {
            goto L_case2;
        }
        if (s_tr == 4 && s_br == 4) {
            goto L_case8;
        }
        if (s_tr == 0 && s_br == 3) {
            goto L_case2;
        }
        if (s_tr == 4 && s_br == 0) {
            goto L_case8;
        }
        *(s32 *)(obj + 28) = push_left_x;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 11:
        *(s32 *)(obj + 28) = push_left_x;
        *(s32 *)(obj + 32) = push_down_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 12:
        *(s32 *)(obj + 32) = push_up_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 13:
        *(s32 *)(obj + 28) = push_right_x;
        *(s32 *)(obj + 32) = push_up_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    case 14:
        *(s32 *)(obj + 28) = push_left_x;
        *(s32 *)(obj + 32) = push_up_y;
        *(u8 *)(obj + 284) = 0;
        return 1;

    default:
        return 1;
    }
}
