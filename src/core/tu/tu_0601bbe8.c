/* Translation unit tu_0601bbe8 (0x0601BBE8..0x0601CF08, 4896 bytes) */
#include "sh2.h"

#define G_0609AB12 (*(u8  *)0x0609AB12u)
#define G_060BFBB4 (*(u32 *)0x060BFBB4u)
#define G_060BFBB8 (*(u8  *)0x060BFBB8u)
#define G_060BFBCC (*(s16 *)0x060BFBCCu)
#define G_060BFC30 (*(s8  *)0x060BFC30u)
#define G_060BFC68 (*(u16 *)0x060BFC68u)

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_0600b2ac(s32 base, s32 offset, s32 scale);
extern s32 FUN_0600b302(s32 size, s32 scale);
extern u32 FUN_0602ba5c(s32 x, s32 y, s32 layer);
extern s32 FUN_06017a20(s32 tile_id);
extern void FUN_0601bb9e(u32 obj);
extern void FUN_0601bbb8(u32 obj);
extern void *FUN_06055fbc(void *dst, s32 val, s32 len);
extern void FUN_0601cf8c(s32 arg0);
extern void FUN_0601d026(s32 val, s32 slot);
extern void FUN_0601d082(s32 val, s32 slot);
extern void FUN_0601d0b8(s32 val, s32 slot);
extern void FUN_0601d138(s32 val, s32 slot);
extern void FUN_0601d198(s32 arg0);

typedef struct {
    s32 pad00[10];  /* 0x00 .. 0x24 */
    s32 f_28;       /* 0x28 */
    s32 f_2c;       /* 0x2C */
} Obj_0601bbe8;

/* @func 0x0601BBE8 MATCHING */
void FUN_0601bbe8(Obj_0601bbe8 *a0)
{
    s32 v = a0->f_2c;

    if (v > 0) {
        a0->f_28 = v;
    } else {
        v = a0->f_28;
        if (v < 0)
            a0->f_2c = v;
    }
}

/* @func 0x0601BBFE MATCHING */
void FUN_0601bbfe(u8 *o)
{
    s32 v = *(volatile s32 *)(o + 44);

    if (v > 0) {
        *(volatile s32 *)(o + 40) = -v;
    } else {
        s32 w = *(volatile s32 *)(o + 40);

        if (w > 0)
            *(volatile s32 *)(o + 44) = -w;
    }
}

typedef struct Obj_0601bf1c {
    u8 pad00[4];                /* 0x00 .. 0x03 */
    struct Obj_0601bf1c *next;  /* 0x04 */
    u8 pad08[7];                /* 0x08 .. 0x0E */
    s8 list_idx;                /* 0x0F */
    u8 pad10[12];               /* 0x10 .. 0x1B */
    s32 x;                      /* 0x1C */
    s32 y;                      /* 0x20 */
    u8 pad24[68];               /* 0x24 .. 0x5B */
    s16 type;                   /* 0x5C */
    u8 pad5e[2];                /* 0x5E .. 0x5F */
    s8 layer;                   /* 0x60 */
    u8 pad61;                   /* 0x61 */
    s8 hit_id;                  /* 0x62 */
    u8 pad63[5];                /* 0x63 .. 0x67 */
    s16 *hit;                   /* 0x68 */
    u8 pad6c[4];                /* 0x6C .. 0x6F */
    u8 *other;                  /* 0x70 */
    u8 pad74[12];               /* 0x74 .. 0x7F */
    u16 flags_80;               /* 0x80 */
    u16 flags_82;               /* 0x82 */
    u8 pad84[40];               /* 0x84 .. 0xAB */
    s16 off_x;                  /* 0xAC */
    s16 off_y;                  /* 0xAE */
    s32 scale_x;                /* 0xB0 */
    s32 scale_y;                /* 0xB4 */
} Obj_0601bf1c;

static s32 check_box_overlap_0601bc68(u8 *obj, s16 *box, s8 dir);

/* @func 0x0601BC18 DECOMPILED */
s32 FUN_0601bc18(u8 *obj)
{
    s32 vx;
    s32 vy;

    vx = *(s32 *)(obj + 40);
    if (vx != 0 && *(s32 *)(obj + 44) != 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0, -1);
    }

    vy = *(s32 *)(obj + 44);

    if (vy < 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0x0605DC24, 0);
    }
    if (vy > 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0x0605DC2C, 1);
    }
    if (vx > 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0x0605DC34, 2);
    }
    if (vx < 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0x0605DC3C, 3);
    }

    return 0;
}

static s32 check_box_overlap_0601bc68(u8 *obj, s16 *box, s8 dir)
{
    s16 a_x1;
    s16 a_x2;
    s16 a_y1;
    s16 a_y2;
    Obj_0601bf1c *cur;

    if (box != (s16 *)0) {
        s16 obj_x;
        s16 obj_y;
        s16 bx0;
        s16 by0;
        s16 bw;
        s16 bh;

        obj_x = (s16)((*(s32 *)(obj + 28) + 0x8000) >> 16);
        obj_y = (s16)((*(s32 *)(obj + 32) + 0x8000) >> 16);

        if ((*(u16 *)(obj + 0x80) & 0x40) != 0) {
            bx0 = (s16)((FUN_060b1b94((s32)box[0] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
            by0 = (s16)((FUN_060b1b94((s32)box[2] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
            bw = (s16)((FUN_060b1b94((s32)box[1] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
            bh = (s16)((FUN_060b1b94((s32)box[3] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
        } else {
            bx0 = box[0];
            by0 = box[2];
            bw = box[1];
            bh = box[3];
        }

        a_x1 = (s16)(obj_x + bx0);
        a_x2 = (s16)(a_x1 + bw);
        a_y1 = (s16)(obj_y + by0);
        a_y2 = (s16)(a_y1 + bh);
    }

    *(u32 *)0x060A485C = 0;
    cur = *(Obj_0601bf1c **)(0x060A13A4 + 4);

    for (;;) {
        s32 scale_x;
        s32 scale_y;
        s16 *hit;
        s8 list_idx;
        s32 list_off;

        cur = cur->next;
        list_idx = cur->list_idx;
        list_off = (s32)(s8)(list_idx * 20);
        if (cur == *(Obj_0601bf1c **)(0x060A136C + list_off)) {
            break;
        }

        if ((cur->flags_82 & 2) == 0) {
            continue;
        }
        if (*(s8 *)0x060A1450 != 0 && *(s8 *)(obj + 96) != cur->layer) {
            continue;
        }

        if ((cur->flags_80 & 0x40) != 0) {
            scale_x = cur->scale_x;
            scale_y = cur->scale_y;
        } else {
            scale_x = 0;
            scale_y = 0;
        }

        cur->hit_id = -1;

        if (box == (s16 *)0) {
            continue;
        }
        if (cur->type != 64) {
            continue;
        }

        hit = cur->hit;
        while (hit != (s16 *)0 && hit[1] != 0) {
            s16 b_x1;
            s16 b_x2;
            s16 b_y1;
            s16 b_y2;

            b_x1 = (s16)((cur->x + 0x8000) >> 16);
            b_x1 = (s16)(b_x1 + FUN_0600b2ac(cur->off_x, hit[0], scale_x));
            b_x2 = (s16)(b_x1 + FUN_0600b302(hit[1], scale_x));

            b_y1 = (s16)((cur->y + 0x8000) >> 16);
            b_y1 = (s16)(b_y1 + FUN_0600b2ac(cur->off_y, hit[2], scale_y));
            b_y2 = (s16)(b_y1 + FUN_0600b302(hit[3], scale_y));

            if (b_x2 >= a_x1 && a_x2 >= b_x1 && b_y2 >= a_y1 && a_y2 >= b_y1) {
                s16 ov_x1;
                s16 ov_x2;
                s16 ov_y1;
                s16 ov_y2;
                s32 result;

                ov_x1 = -1;
                ov_x2 = -1;
                ov_y1 = -1;
                ov_y2 = -1;

                if (b_x1 <= a_x1) {
                    ov_x1 = (s16)(b_x2 - a_x1);
                }
                if (a_x2 <= b_x2) {
                    ov_x2 = (s16)(a_x2 - b_x1);
                }
                if (b_y1 <= a_y1) {
                    ov_y1 = (s16)(b_y2 - a_y1);
                }
                if (a_y2 <= b_y2) {
                    ov_y2 = (s16)(a_y2 - b_y1);
                }

                result = 0;
                switch (dir) {
                case 0:
                    if (ov_x2 > 0 && ov_x1 > 0) {
                        result = 1;
                    }
                    break;
                case 1:
                    if (ov_x2 > 0 && ov_x1 > 0) {
                        result = 1;
                    }
                    break;
                case 2:
                    if (ov_y1 > 0 && ov_y2 > 0) {
                        result = 1;
                    }
                    break;
                case 3:
                    if (ov_y1 > 0 && ov_y2 > 0) {
                        result = 1;
                    }
                    break;
                }

                if (result != 0) {
                    *(Obj_0601bf1c **)0x060A485C = cur;
                    cur->hit_id = *(s8 *)(obj + 0xFB);
                }
                return result;
            }

            hit += 4;
        }
    }

    return 0;
}

s32 FUN_0601c2b8(u8 *obj, s16 pos_x, s16 pos_y,
                 s16 a_x0, s16 a_y0, s16 a_x1, s16 a_y1,
                 s16 b_x0, s16 b_y0, s16 b_x1, s16 b_y1);

/* @func 0x0601BF1C DECOMPILED */
u32 FUN_0601bf1c(u8 *obj, s16 *box)
{
    s16 obj_x;
    s16 obj_y;
    s16 bx0;
    s16 by0;
    s16 bw;
    s16 bh;
    s16 a_x1;
    s16 a_x2;
    s16 a_y1;
    s16 a_y2;
    u32 flags;

    obj_x = (s16)((*(s32 *)(obj + 28) + 0x8000) >> 16);
    obj_y = (s16)((*(s32 *)(obj + 32) + 0x8000) >> 16);

    if ((*(u16 *)(obj + 0x80) & 0x40) != 0) {
        bx0 = (s16)((FUN_060b1b94((s32)box[0] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
        by0 = (s16)((FUN_060b1b94((s32)box[2] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
        bw = (s16)((FUN_060b1b94((s32)box[1] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
        bh = (s16)((FUN_060b1b94((s32)box[3] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
    } else {
        bx0 = box[0];
        by0 = box[2];
        bw = box[1];
        bh = box[3];
    }

    a_x1 = (s16)(obj_x + bx0);
    a_x2 = (s16)(a_x1 + bw);
    a_y1 = (s16)(obj_y + by0);
    a_y2 = (s16)(a_y1 + bh);

    flags = 0;
    {
        Obj_0601bf1c *cur = *(Obj_0601bf1c **)(0x060A13A4u + 4);

        for (;;) {
            s32 scale_x;
            s32 scale_y;
            s16 *hit;
            s8 list_idx;
            s32 list_off;

            cur = cur->next;
            list_idx = cur->list_idx;
            list_off = (s32)(s8)(list_idx * 20);
            if (cur == *(Obj_0601bf1c **)(0x060A136C + list_off)) {
                break;
            }

            if ((cur->flags_82 & 2) == 0) {
                continue;
            }
            if (*(s8 *)0x060A1450 != 0 && *(s8 *)(obj + 96) != cur->layer) {
                continue;
            }

            if ((cur->flags_80 & 0x40) != 0) {
                scale_x = cur->scale_x;
                scale_y = cur->scale_y;
            } else {
                scale_x = 0;
                scale_y = 0;
            }

            hit = cur->hit;
            while (hit != (s16 *)0 && hit[1] != 0) {
                s16 b_x1;
                s16 b_x2;
                s16 b_y1;
                s16 b_y2;

                b_x1 = (s16)((cur->x + 0x8000) >> 16);
                b_x1 = (s16)(b_x1 + FUN_0600b2ac(cur->off_x, hit[0], scale_x));
                b_x2 = (s16)(b_x1 + FUN_0600b302(hit[1], scale_x));

                b_y1 = (s16)((cur->y + 0x8000) >> 16);
                b_y1 = (s16)(b_y1 + FUN_0600b2ac(cur->off_y, hit[2], scale_y));
                b_y2 = (s16)(b_y1 + FUN_0600b302(hit[3], scale_y));

                if (b_x2 >= a_x1 && a_x2 >= b_x1 && b_y2 >= a_y1 && a_y2 >= b_y1) {
                    cur->other = obj;
                    if (cur->type != 16) {
                        flags |= (u32)FUN_0601c2b8(obj, obj_x, obj_y,
                                                   a_x1, a_y1, a_x2, a_y2,
                                                   b_x1, b_y1, b_x2, b_y2);
                    }
                }

                hit += 4;
            }
        }
    }
    {
        Obj_0601bf1c *cur = *(Obj_0601bf1c **)(0x060A1390u + 4);

        for (;;) {
            s32 scale_x;
            s32 scale_y;
            s16 *hit;
            s8 list_idx;
            s32 list_off;

            cur = cur->next;
            list_idx = cur->list_idx;
            list_off = (s32)(s8)(list_idx * 20);
            if (cur == *(Obj_0601bf1c **)(0x060A136C + list_off)) {
                break;
            }

            if ((cur->flags_82 & 2) == 0) {
                continue;
            }
            if (*(s8 *)0x060A1450 != 0 && *(s8 *)(obj + 96) != cur->layer) {
                continue;
            }

            if ((cur->flags_80 & 0x40) != 0) {
                scale_x = cur->scale_x;
                scale_y = cur->scale_y;
            } else {
                scale_x = 0;
                scale_y = 0;
            }

            hit = cur->hit;
            while (hit != (s16 *)0 && hit[1] != 0) {
                s16 b_x1;
                s16 b_x2;
                s16 b_y1;
                s16 b_y2;

                b_x1 = (s16)((cur->x + 0x8000) >> 16);
                b_x1 = (s16)(b_x1 + FUN_0600b2ac(cur->off_x, hit[0], scale_x));
                b_x2 = (s16)(b_x1 + FUN_0600b302(hit[1], scale_x));

                b_y1 = (s16)((cur->y + 0x8000) >> 16);
                b_y1 = (s16)(b_y1 + FUN_0600b2ac(cur->off_y, hit[2], scale_y));
                b_y2 = (s16)(b_y1 + FUN_0600b302(hit[3], scale_y));

                if (b_x2 >= a_x1 && a_x2 >= b_x1 && b_y2 >= a_y1 && a_y2 >= b_y1) {
                    cur->other = obj;
                    if (cur->type != 16) {
                        flags |= (u32)FUN_0601c2b8(obj, obj_x, obj_y,
                                                   a_x1, a_y1, a_x2, a_y2,
                                                   b_x1, b_y1, b_x2, b_y2);
                    }
                }

                hit += 4;
            }
        }
    }

    return flags;
}

/* @func 0x0601C2B8 DECOMPILED */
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
            *(s32 *)(obj + 28) = x_right;
        }
        if (dx_l >= dy_t) {
            *(s32 *)(obj + 32) = y_bottom;
        }
        break;
    case 2:
        if (dx_r <= dy_t) {
            *(s32 *)(obj + 28) = x_left;
        }
        if (dx_r >= dy_t) {
            *(s32 *)(obj + 32) = y_bottom;
        }
        break;
    case 3:
        *(s32 *)(obj + 32) = y_bottom;
        break;
    case 4:
        if (dx_l <= dy_b) {
            *(s32 *)(obj + 28) = x_right;
        }
        if (dx_l >= dy_b) {
            *(s32 *)(obj + 32) = y_top;
        }
        break;
    case 5:
        *(s32 *)(obj + 28) = x_right;
        break;
    case 6:
        break;
    case 7:
        *(s32 *)(obj + 28) = x_right;
        *(s32 *)(obj + 32) = y_bottom;
        break;
    case 8:
        if (dx_r <= dy_b) {
            *(s32 *)(obj + 28) = x_left;
        }
        if (dx_r >= dy_b) {
            *(s32 *)(obj + 32) = y_top;
        }
        break;
    case 9:
        break;
    case 10:
        *(s32 *)(obj + 28) = x_left;
        break;
    case 11:
        *(s32 *)(obj + 28) = x_left;
        *(s32 *)(obj + 32) = y_bottom;
        break;
    case 12:
        *(s32 *)(obj + 32) = y_top;
        break;
    case 13:
        *(s32 *)(obj + 28) = x_right;
        *(s32 *)(obj + 32) = y_top;
        break;
    case 14:
        *(s32 *)(obj + 28) = x_left;
        *(s32 *)(obj + 32) = y_top;
        break;
    default:
        break;
    }

    return 1;
}

/* @func 0x0601C4BA DECOMPILED */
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
            FUN_0601bbe8((Obj_0601bbe8 *)obj);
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
            FUN_0601bbfe((u8 *)obj);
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

typedef struct {
    u8 f0 : 2;
    u8 f1 : 5;
    u8 pad0 : 1;
    u8 f2 : 4;
    u8 f3 : 3;
    u8 pad1 : 1;
    u8 f4 : 2;
    u8 pad2 : 6;
} StageEntry_0601cd1c;

/* @func 0x0601CD1C DECOMPILED */
void FUN_0601cd1c(void)
{
    u8 *base;
    const u8 *src;
    const StageEntry_0601cd1c *stage_tbl;
    const StageEntry_0601cd1c *p;
    u16 saved;
    s32 i;

    G_0609AB12 = 0u;

    if (G_060BFBB4 == 0u) {
        base = (u8 *)0x060BFC4Au;

        for (i = 0; i < 3; i++) {
            FUN_06055fbc((void *)(base + (s8)(i * 10)), 0, 10);

            src = (const u8 *)(0x0605E066u + (s32)(s8)(i * 7));
            (base + (s8)(i * 10))[0] = src[0];
            FUN_0601d026((s8)src[1], i);
            FUN_0601d0b8((s8)src[2], i);
            FUN_0601d082((s8)src[3], i);
            FUN_0601d138((s8)src[4], i);
            (base + (s8)(i * 10))[6] = src[5];
            (base + (s8)(i * 10))[7] = src[6];
            *(u8 *)(0x060A48FCu + i) = (base + (s8)(i * 10))[0];
        }

        if (G_060BFBB8 != 0u) {
            stage_tbl = (const StageEntry_0601cd1c *)(0x0605DD84u + (s16)(G_060BFBCC * 9));
            for (i = 0; i < 3; i++) {
                FUN_06055fbc((void *)(base + (s8)(i * 10)), 0, 10);

                p = stage_tbl + i;
                (base + (s8)(i * 10))[0] = p->f0;
                FUN_0601d026((s32)p->f1, i);
                FUN_0601d0b8((s32)p->f1, i);
                FUN_0601d082((s32)p->f2, i);
                FUN_0601d138((s32)p->f2, i);
                (base + (s8)(i * 10))[5] = p->f3;
                (base + (s8)(i * 10))[6] = p->f4;
                (base + (s8)(i * 10))[7] = 0u;
                *(u8 *)(0x060A48FCu + i) = (base + (s8)(i * 10))[0];
            }
        }

        G_060BFC68 = 0u;
        FUN_0601cf8c(0);
    } else {
        saved = G_060BFC68;
        G_060BFC68 = 0u;
        FUN_0601cf8c((s32)saved);
    }

    FUN_0601d198((s32)G_060BFC30);
}
