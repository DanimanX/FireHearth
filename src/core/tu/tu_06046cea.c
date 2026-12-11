/* Translation unit tu_06046cea (0x06046CEA..0x060496C4) */
#include "sh2.h"

extern s16 FUN_0600b2ac(s16 anchor, s16 offset, s32 scale);
extern s16 FUN_0600b302(s16 size, s32 scale);
extern s32 FUN_0601c2b8(u8 *obj, s32 prev_hit, s16 py, s32 left, s32 top,
                        s32 right_p1, s32 bottom_p1,
                        s32 ox, s32 oy, s32 oright_p1, s32 obottom_p1);
extern s32 FUN_0602ba5c(s16 x, s16 y, s32 layer);
extern s16 FUN_060b1bc4(u32 v);
extern void FUN_060b1ba8(u32, u32);
extern u32 FUN_060b1e28(u32, u32);

#define CAMERA_STATE_PTR    ((u8 *)0x060A1458)
#define ENTITY_LIST_HEAD    (*(u8 **)(0x060A13A4 + 4))
#define LIST_SENTINEL_BASE  ((u8 *)0x060A136C)
#define G_060A481C (*(volatile u32 *)0x060A481C)

/* @func 0x06046CEA DECOMPILED */
s32 FUN_06046cea(u8 *obj)
{
    s16 *box;
    s16 *obox;
    u8 *cam;
    u8 *cur;
    u8 *sentinel;
    s16 px;
    s16 py;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s32 left32;
    s32 right32;
    s32 top32;
    s32 bottom32;
    s32 right_p1;
    s32 bottom_p1;
    s32 cam_x0;
    s32 cam_x1;
    s32 cam_y0;
    s32 cam_y1;
    s32 hit_result;
    s32 hit;
    s32 scale_x;
    s32 scale_y;
    s16 ox;
    s16 oy;
    s16 oright;
    s16 obottom;
    s32 oright32;
    s8 list_idx;
    s8 list_off;
    s16 dx_left;
    s16 dx_right;
    s16 dy_top;
    s16 dy_bot;
    s8 layer;
    u8 tl;
    u8 tr;
    u8 bl;
    u8 br;
    s32 push_right;
    s32 push_left;
    s32 push_down;
    s32 push_up;
    u32 mask;

    box = *(s16 **)(obj + 104);
    px = (s16)((u32)(*(s32 *)(obj + 28) + 0x00008000L) >> 16);
    py = (s16)((u32)(*(s32 *)(obj + 32) + 0x00008000L) >> 16);

    left = (s16)(px + box[0]);
    right = (s16)(left + box[1]);
    top = (s16)(py + box[2]);
    bottom = (s16)(top + box[3]);

    cam = CAMERA_STATE_PTR;
    left32 = (s32)left;
    cam_x0 = (s32)(s16)((u32)(*(s32 *)(cam + 16) + 0x00008000L) >> 16);
    if (left32 < cam_x0) {
        return 0;
    }

    right32 = (s32)right;
    cam_x1 = (s32)(s16)((u32)(*(s32 *)(cam + 24) + 0x00008000L) >> 16) + 320;
    if (cam_x1 < right32) {
        return 0;
    }

    top32 = (s32)top;
    cam_y0 = (s32)(s16)((u32)(*(s32 *)(cam + 20) + 0x00008000L) >> 16);
    if (top32 < cam_y0) {
        return 0;
    }

    bottom32 = (s32)bottom;
    cam_y1 = (s32)(s16)((u32)(*(s32 *)(cam + 28) + 0x00008000L) >> 16) + 224;
    if (cam_y1 < bottom32) {
        return 0;
    }

    hit_result = 0;
    hit = 0;
    cur = *(u8 **)(ENTITY_LIST_HEAD + 4);
    bottom_p1 = bottom32 + 1;
    right_p1 = right32 + 1;

    for (;;) {
        list_idx = *(s8 *)(cur + 15);
        list_off = (s8)((s32)list_idx * 20);
        sentinel = *(u8 **)(LIST_SENTINEL_BASE + (s32)list_off);
        if (cur == sentinel) {
            break;
        }

        if (cur != obj && (*(u16 *)(cur + 0x82) & 2) != 0) {
            if ((*(u16 *)(cur + 0x80) & 0x40) != 0) {
                scale_x = *(s32 *)(cur + 0xB0);
                scale_y = *(s32 *)(cur + 0xB4);
            } else {
                scale_x = 0;
                scale_y = 0;
            }

            obox = *(s16 **)(cur + 104);
            while (obox != (s16 *)0 && obox[1] != 0) {
                ox = (s16)((u32)(*(s32 *)(cur + 28) + 0x00008000L) >> 16);
                ox = (s16)(ox + FUN_0600b2ac(*(s16 *)(cur + 0xAC), obox[0], scale_x));
                oright = (s16)(ox + FUN_0600b302(obox[1], scale_x));

                oy = (s16)((u32)(*(s32 *)(cur + 32) + 0x00008000L) >> 16);
                oy = (s16)(oy + FUN_0600b2ac(*(s16 *)(cur + 0xAE), obox[2], scale_y));
                obottom = (s16)(oy + FUN_0600b302(obox[3], scale_y));

                oright32 = (s32)oright;
                if (oright32 >= left32 && right32 >= (s32)ox &&
                    (s32)obottom >= top32 && bottom32 >= (s32)oy) {
                    if (*(s16 *)(cur + 92) != 16) {
                        hit = FUN_0601c2b8(obj, hit, py, left32, top32,
                                           right_p1, bottom_p1,
                                           (s32)ox, (s32)oy,
                                           oright32 + 1, (s32)obottom + 1);
                        if (hit == 1) {
                            hit_result |= hit;
                        }
                    }
                }
                obox += 4;
            }
        }
        cur = *(u8 **)(cur + 4);
    }

    if (hit_result != 0) {
        return hit_result;
    }

    dx_left = (s16)(16 - (left & 15));
    dx_right = (s16)((right & 15) + 1);
    dy_top = (s16)(16 - (top & 15));
    dy_bot = (s16)((bottom & 15) + 1);

    layer = *(s8 *)(obj + 96);
    tl = (u8)((FUN_0602ba5c(left, top, layer) & 0x7F) == 0x7F);
    tr = (u8)((FUN_0602ba5c(right, top, layer) & 0x7F) == 0x7F);
    bl = (u8)((FUN_0602ba5c(left, bottom, layer) & 0x7F) == 0x7F);
    br = (u8)((FUN_0602ba5c(right, bottom, layer) & 0x7F) == 0x7F);

    push_right = (s32)(px + dx_left) << 16;
    push_left = (s32)(px - dx_right) << 16;
    push_down = (s32)(py + dy_top) << 16;
    push_up = (s32)(py - dy_bot) << 16;

    mask = ((u32)br << 3) | ((u32)bl << 2) | ((u32)tr << 1) | (u32)tl;

    switch (mask) {
    case 0:
        return 0;
    case 1:
        if (dx_left <= dy_top) {
            *(s32 *)(obj + 28) = push_right;
        }
        if (dx_left >= dy_top) {
            *(s32 *)(obj + 32) = push_down;
        }
        break;
    case 2:
        if (dx_right <= dy_top) {
            *(s32 *)(obj + 28) = push_left;
        }
        if (dx_right >= dy_top) {
            *(s32 *)(obj + 32) = push_down;
        }
        break;
    case 3:
        *(s32 *)(obj + 32) = push_down;
        break;
    case 4:
        if (dx_left <= dy_bot) {
            *(s32 *)(obj + 28) = push_right;
        }
        if (dx_left >= dy_bot) {
            *(s32 *)(obj + 32) = push_up;
        }
        break;
    case 5:
        *(s32 *)(obj + 28) = push_right;
        break;
    case 6:
        break;
    case 7:
        *(s32 *)(obj + 28) = push_right;
        *(s32 *)(obj + 32) = push_down;
        break;
    case 8:
        if (dx_right <= dy_bot) {
            *(s32 *)(obj + 28) = push_left;
        }
        if (dx_right >= dy_bot) {
            *(s32 *)(obj + 32) = push_up;
        }
        break;
    case 9:
        break;
    case 10:
        *(s32 *)(obj + 28) = push_left;
        break;
    case 11:
        *(s32 *)(obj + 28) = push_left;
        *(s32 *)(obj + 32) = push_down;
        break;
    case 12:
        *(s32 *)(obj + 32) = push_up;
        break;
    case 13:
        *(s32 *)(obj + 28) = push_right;
        *(s32 *)(obj + 32) = push_up;
        break;
    case 14:
        *(s32 *)(obj + 28) = push_left;
        *(s32 *)(obj + 32) = push_up;
        break;
    default:
        break;
    }

    return 1;
}

/* @func 0x0604838C DECOMPILED */
s32 FUN_0604838c(u8 *ent)
{
    const s16 *bbox;
    volatile s16 cx;
    volatile s16 cy;
    volatile s16 x0;
    volatile s16 x1;
    volatile s16 y0;
    volatile s16 y1;
    volatile s16 pen_left;
    volatile s16 pen_right;
    volatile s16 pen_top;
    volatile s16 pen_bot;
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
    mask = (u32)((FUN_0602ba5c(x0, y0, layer) & 0xFF) != 0)
         | ((u32)((FUN_0602ba5c(x1, y0, layer) & 0xFF) != 0) << 1)
         | ((u32)((FUN_0602ba5c(x0, y1, layer) & 0xFF) != 0) << 2)
         | ((u32)((FUN_0602ba5c(x1, y1, layer) & 0xFF) != 0) << 3);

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

/* @func 0x060495A0 DECOMPILED */
s32 FUN_060495a0(u32 p)
{
    u32 head;
    s16 lo;
    s16 hi;

    head = G_060A481C;                      /* mov.l @r3,r2 */
    lo = FUN_060b1bc4(*(u32 *)(p + 8) - *(u32 *)(head + 28));
    head = G_060A481C;                      /* mov.l @r3,r2 again */
    hi = FUN_060b1bc4(*(u32 *)(p + 12) - *(u32 *)(head + 32));

    if (lo < -128 || lo > 128)              /* cmp/ge r6,r4 / cmp/gt r7,r4 */
        return 0;                           /* mov #0,r0 */
    if (hi < -128 || hi > 128)              /* exts.w r5,r4 / same pair */
        return 0;
    return 1;                               /* mov #1,r0 */
}

/* @func 0x0604960E DECOMPILED */
void FUN_0604960e(u32 *params)
{
    u32 *work_ram = (u32 *)G_060A481C;
    u32 diff_a = params[2] - work_ram[7];
    u32 diff_b = params[3] - work_ram[8];
    u32 abs_a, abs_b;

    if ((s32)diff_a >= 0) {
        abs_a = diff_a;
    } else {
        abs_a = -diff_a;
    }

    if ((s32)diff_b >= 0) {
        abs_b = diff_b;
    } else {
        abs_b = -diff_b;
    }

    if ((s32)abs_a > (s32)abs_b) {
        FUN_060b1ba8(abs_b, abs_a);
        FUN_060b1e28(0x00010000, 0);
    } else {
        FUN_060b1ba8(abs_a, abs_b);
        FUN_060b1e28(0x00010000, 0);
    }
}
