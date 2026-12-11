/* Translation unit tu_0600c560 (0x0600C560..0x0600CBB8, 1624 bytes) */
#include "sh2.h"

#define G_060A1458 (*(volatile u32 *)0x060A1458)
#define G_060A145C (*(volatile u32 *)0x060A145C)
#define G_060A481C (*(volatile u32 *)0x060A481C)

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_0600b2ac(s32 base, s32 offset, s32 scale);
extern s32 FUN_0600b302(s32 size, s32 scale);
extern u32 FUN_0601c2b8(u8 *obj, s32 obj_x, s32 obj_y,
                        s32 a_x1, s32 a_y1, s32 a_x2, s32 a_y2,
                        s32 b_x1, s32 b_y1, s32 b_x2, s32 b_y2);
extern s32 FUN_0602ba5c(s32 x, s32 y, s32 layer);
extern s32 FUN_0600c4d8(u32 obj, u32 pos, u32 flags);
extern u32 FUN_0600c338(u32 p);

u32 FUN_0600ca66(u32 obj, u32 start, u32 step);
s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1);

/* @func 0x0600C560 DECOMPILED */
u32 FUN_0600c560(u8 *obj)
{
    s16 *box;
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
    u8 *cam;
    s32 cam_min_x;
    s32 cam_max_x;
    s32 cam_min_y;
    s32 cam_max_y;
    u32 flags;
    u8 *cur;
    s16 dx_left;
    s16 dx_right;
    s16 dy_top;
    s16 dy_bot;
    s32 t_tl;
    s32 t_tr;
    s32 t_bl;
    s32 t_br;
    u8 c_tl;
    u8 c_tr;
    u8 c_bl;
    u8 c_br;
    s32 push_down;
    s32 push_right;
    s32 push_left;
    s32 push_up;
    u32 mask;

    box = *(s16 **)(obj + 104);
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

    cam = (u8 *)0x060A1458;
    cam_min_x = (s16)((*(s32 *)(cam + 16) + 0x8000) >> 16);
    if ((s32)a_x1 < cam_min_x) {
        return 0;
    }
    cam_max_x = (s16)((*(s32 *)(cam + 24) + 0x8000) >> 16) + 320;
    if ((s32)a_x2 > cam_max_x) {
        return 0;
    }
    cam_min_y = (s16)((*(s32 *)(cam + 20) + 0x8000) >> 16);
    if ((s32)a_y1 < cam_min_y) {
        return 0;
    }
    cam_max_y = (s16)((*(s32 *)(cam + 28) + 0x8000) >> 16) + 224;
    if ((s32)a_y2 > cam_max_y) {
        return 0;
    }

    flags = 0;
    cur = *(u8 **)(0x060A13A4 + 4);
    cur = *(u8 **)(cur + 4);

    for (;;) {
        s8 list_idx;
        s32 list_off;
        s32 scale_x;
        s32 scale_y;
        s16 *hit;

        list_idx = *(s8 *)(cur + 15);
        list_off = (s32)(s8)(list_idx * 20);
        if (cur == *(u8 **)(0x060A136C + list_off)) {
            break;
        }

        if (cur != obj) {
            if (*(s16 *)(obj + 92) == 64 || (*(u16 *)(cur + 0x82) & 2) != 0) {
                if ((*(u16 *)(cur + 0x80) & 0x40) != 0) {
                    scale_x = *(s32 *)(cur + 0xB0);
                    scale_y = *(s32 *)(cur + 0xB4);
                } else {
                    scale_x = 0;
                    scale_y = 0;
                }

                hit = *(s16 **)(cur + 104);
                while (hit != (s16 *)0 && hit[1] != 0) {
                    s16 b_x1;
                    s16 b_x2;
                    s16 b_y1;
                    s16 b_y2;

                    b_x1 = (s16)((*(s32 *)(cur + 28) + 0x8000) >> 16);
                    b_x1 = (s16)(b_x1 + FUN_0600b2ac(*(s16 *)(cur + 0xAC), hit[0], scale_x));
                    b_x2 = (s16)(b_x1 + FUN_0600b302(hit[1], scale_x));

                    b_y1 = (s16)((*(s32 *)(cur + 32) + 0x8000) >> 16);
                    b_y1 = (s16)(b_y1 + FUN_0600b2ac(*(s16 *)(cur + 0xAE), hit[2], scale_y));
                    b_y2 = (s16)(b_y1 + FUN_0600b302(hit[3], scale_y));

                    if (b_x2 > a_x1 && a_x2 > b_x1 && b_y2 > a_y1 && a_y2 > b_y1) {
                        if (*(s16 *)(cur + 92) != 16) {
                            u32 res;

                            res = FUN_0601c2b8(obj, obj_x, obj_y,
                                               a_x1, a_y1, a_x2 + 1, a_y2 + 1,
                                               b_x1, b_y1, b_x2 + 1, b_y2 + 1);
                            if (res == 1) {
                                flags |= res;
                            }
                        }
                    }

                    hit += 4;
                }
            }
        }

        cur = *(u8 **)(cur + 4);
    }

    if (flags != 0) {
        return flags;
    }

    dx_left = (s16)(16 - (a_x1 & 15));
    dx_right = (s16)((a_x2 & 15) + 1);
    dy_top = (s16)(16 - (a_y1 & 15));
    dy_bot = (s16)((a_y2 & 15) + 1);

    t_tl = FUN_0602ba5c(a_x1, a_y1, *(s8 *)(obj + 96));
    t_tr = FUN_0602ba5c(a_x2, a_y1, *(s8 *)(obj + 96));
    t_bl = FUN_0602ba5c(a_x1, a_y2, *(s8 *)(obj + 96));
    t_br = FUN_0602ba5c(a_x2, a_y2, *(s8 *)(obj + 96));

    c_tl = (u8)((t_tl & 0x7F) == 0x7F);
    c_tr = (u8)((t_tr & 0x7F) == 0x7F);
    c_bl = (u8)((t_bl & 0x7F) == 0x7F);
    c_br = (u8)((t_br & 0x7F) == 0x7F);

    if (*(s16 *)(obj + 92) == 0x0200) {
        c_tl = (u8)(c_tl | ((t_tl & 0x80) == 0x80));
        c_tr = (u8)(c_tr | ((t_tr & 0x80) == 0x80));
        c_bl = (u8)(c_bl | ((t_bl & 0x80) == 0x80));
        c_br = (u8)(c_br | ((t_br & 0x80) == 0x80));
    }

    if (*(s16 *)(obj + 92) == 64) {
        c_tl = (u8)(c_tl | ((t_tl & 0x7F) == 5));
        c_tr = (u8)(c_tr | ((t_tr & 0x7F) == 5));
        c_bl = (u8)(c_bl | ((t_bl & 0x7F) == 5));
        c_br = (u8)(c_br | ((t_br & 0x7F) == 5));
    }

    push_down = (s32)((s32)obj_y + (s32)dy_top) << 16;
    push_right = (s32)((s32)obj_x + (s32)dx_left) << 16;
    push_left = (s32)((s32)obj_x - (s32)dx_right) << 16;
    push_up = (s32)((s32)obj_y - (s32)dy_bot) << 16;

    mask = (u32)c_tl | ((u32)c_tr << 1) | ((u32)c_bl << 2) | ((u32)c_br << 3);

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

/* @func 0x0600CA10 DECOMPILED */
s32 FUN_0600ca10(u32 *p, s16 x0, s16 y0, s16 x1, s16 y1)
{
    s16 cx;
    s16 cy;

    cx = (s16)((u32)(p[7] - G_060A1458 + 0x8000u) >> 16);
    cy = (s16)((u32)(p[8] - G_060A145C + 0x8000u) >> 16);

    if (cx < x0)
        return 0;
    if (cx > x1)
        return 0;
    if (cy < y0)
        return 0;
    if (cy > y1)
        return 0;
    return 1;
}

/* @func 0x0600CA66 DECOMPILED */
u32 FUN_0600ca66(u32 obj, u32 start, u32 step)
{
    s32 half = (s16)step;
    s32 d = half < 0 ? -half : half;
    s32 alt = -d;
    s32 pos = (s32)start;

    for (;;) {
        if ((s8)FUN_0600c4d8(obj, (u32)pos, 1) != 0) {
            alt -= d;
            if ((u32)(u16)alt >= (u32)(u16)d)
                pos += (s32)step;
            else
                return start;
        } else {
            return (u32)pos;
        }
    }
}

/* @func 0x0600CAC8 DECOMPILED */
void FUN_0600cac8(u32 a, u32 b, u32 c)
{
    u32 base, t, r5, bias;

    base = FUN_0600c338(G_060A481C);
    t = base + (u16)b;

    switch (c) {
    case 0:
        r5 = (t + 0x1000) & 0xE000;
        bias = 0x2000;
        break;
    case 1:
        r5 = (t + 0x2000) & 0xC000;
        bias = 0x4000;
        break;
    case 2:
        r5 = (t & 0xC000) + 0x2000;
        bias = 0x4000;
        break;
    default:
        r5 = 0xC000;
        bias = 0;
        break;
    }

    if ((s32)((u16)r5 - (u16)t) < 0)
        bias = (u32)-(s32)bias;

    FUN_0600ca66(a, r5, bias);
}

/* @func 0x0600CB32 DECOMPILED */
void FUN_0600cb32(u8 *arg)
{
    volatile u8 *g = (volatile u8 *)G_060A481C;

    FUN_0600cb56(*(volatile u32 *)(g + 0x1C), *(volatile u32 *)(g + 0x20),
                 *(volatile u32 *)(arg + 0x1C), *(volatile u32 *)(arg + 0x20));
}

/* @func 0x0600CB56 DECOMPILED */
s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 dx = (s16)(((u32)(x1 - x0) + 0x8000u) >> 16);
    s32 dy = (s16)(((u32)(y1 - y0) + 0x8000u) >> 16);

    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;

    return (s32)((u32)dx * (u32)dx + (u32)dy * (u32)dy);
}

/* @func 0x0600CB8A DECOMPILED */
typedef struct {
    u8 pad[93];
    s8 f5d;
} Sub_0600cb8a;

typedef struct {
    u8 pad[108];
    Sub_0600cb8a *f6c;
} Obj_0600cb8a;

s32 FUN_0600cb8a(Obj_0600cb8a *o)
{
    Sub_0600cb8a *s = o->f6c;

    if (s != 0)
        return s->f5d & 1;
    return 0;
}
