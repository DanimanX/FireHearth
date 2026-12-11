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
extern s8 FUN_0600c4d8(u32 obj, u16 angle, s16 speed);
extern u32 FUN_0600c338(u32 p);

u16 FUN_0600ca66(u32 obj, u16 start, s16 step);
s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1);

typedef struct {
    s16 x;
    s16 w;
    s16 y;
    s16 h;
} Hitbox_0600c560;

typedef struct Obj_0600c560 {
    u8 pad0[4];
    struct Obj_0600c560 *next;
    u8 pad1[7];
    s8 list_idx;
    u8 pad2[12];
    s32 x;
    s32 y;
    u8 pad3[56];
    s16 type;
    u8 pad4[2];
    s8 layer;
    u8 pad5[7];
    Hitbox_0600c560 *box;
    u8 pad6[20];
    u16 f80;
    u16 f82;
    u8 pad7[40];
    s16 fAC;
    s16 fAE;
    s32 scale_x;
    s32 scale_y;
} Obj_0600c560;

/* @func 0x0600C560 DECOMPILED */
u32 FUN_0600c560(Obj_0600c560 *obj)
{
    Hitbox_0600c560 *box;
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
    Obj_0600c560 *cur;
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

    box = obj->box;
    obj_x = (s16)((obj->x + 0x8000) >> 16);
    obj_y = (s16)((obj->y + 0x8000) >> 16);

    if ((obj->f80 & 0x40) != 0) {
        bx0 = (s16)((FUN_060b1b94((s32)box->x << 16, obj->scale_x) + 0x8000) >> 16);
        by0 = (s16)((FUN_060b1b94((s32)box->y << 16, obj->scale_y) + 0x8000) >> 16);
        bw = (s16)((FUN_060b1b94((s32)box->w << 16, obj->scale_x) + 0x8000) >> 16);
        bh = (s16)((FUN_060b1b94((s32)box->h << 16, obj->scale_y) + 0x8000) >> 16);
    } else {
        bx0 = box->x;
        by0 = box->y;
        bw = box->w;
        bh = box->h;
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
    cur = *(Obj_0600c560 **)(0x060A13A4 + 4);
    cur = cur->next;

    for (;;) {
        s8 list_idx;
        s32 list_off;
        s32 scale_x;
        s32 scale_y;
        Hitbox_0600c560 *hit;

        list_idx = cur->list_idx;
        list_off = (s32)(s8)(list_idx * 20);
        if (cur == *(Obj_0600c560 **)(0x060A136C + list_off)) {
            break;
        }

        if (cur != obj) {
            if (obj->type == 64 || (cur->f82 & 2) != 0) {
                if ((cur->f80 & 0x40) != 0) {
                    scale_x = cur->scale_x;
                    scale_y = cur->scale_y;
                } else {
                    scale_x = 0;
                    scale_y = 0;
                }

                hit = cur->box;
                while (hit != (Hitbox_0600c560 *)0 && hit->w != 0) {
                    s16 b_x1;
                    s16 b_x2;
                    s16 b_y1;
                    s16 b_y2;

                    b_x1 = (s16)((cur->x + 0x8000) >> 16);
                    b_x1 = (s16)(b_x1 + FUN_0600b2ac(cur->fAC, hit->x, scale_x));
                    b_x2 = (s16)(b_x1 + FUN_0600b302(hit->w, scale_x));

                    b_y1 = (s16)((cur->y + 0x8000) >> 16);
                    b_y1 = (s16)(b_y1 + FUN_0600b2ac(cur->fAE, hit->y, scale_y));
                    b_y2 = (s16)(b_y1 + FUN_0600b302(hit->h, scale_y));

                    if (b_x2 > a_x1 && a_x2 > b_x1 && b_y2 > a_y1 && a_y2 > b_y1) {
                        if (cur->type != 16) {
                            u32 res;

                            res = FUN_0601c2b8((u8 *)obj, obj_x, obj_y,
                                               a_x1, a_y1, a_x2 + 1, a_y2 + 1,
                                               b_x1, b_y1, b_x2 + 1, b_y2 + 1);
                            if (res == 1) {
                                flags |= res;
                            }
                        }
                    }

                    hit++;
                }
            }
        }

        cur = cur->next;
    }

    if (flags != 0) {
        return flags;
    }

    dx_left = (s16)(16 - (a_x1 & 15));
    dx_right = (s16)((a_x2 & 15) + 1);
    dy_top = (s16)(16 - (a_y1 & 15));
    dy_bot = (s16)((a_y2 & 15) + 1);

    t_tl = FUN_0602ba5c(a_x1, a_y1, obj->layer);
    t_tr = FUN_0602ba5c(a_x2, a_y1, obj->layer);
    t_bl = FUN_0602ba5c(a_x1, a_y2, obj->layer);
    t_br = FUN_0602ba5c(a_x2, a_y2, obj->layer);

    c_tl = (u8)((t_tl & 0x7F) == 0x7F);
    c_tr = (u8)((t_tr & 0x7F) == 0x7F);
    c_bl = (u8)((t_bl & 0x7F) == 0x7F);
    c_br = (u8)((t_br & 0x7F) == 0x7F);

    if (obj->type == 0x0200) {
        c_tl = (u8)(c_tl | ((t_tl & 0x80) == 0x80));
        c_tr = (u8)(c_tr | ((t_tr & 0x80) == 0x80));
        c_bl = (u8)(c_bl | ((t_bl & 0x80) == 0x80));
        c_br = (u8)(c_br | ((t_br & 0x80) == 0x80));
    }

    if (obj->type == 64) {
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
            obj->x = push_right;
        }
        if (dx_left >= dy_top) {
            obj->y = push_down;
        }
        break;
    case 2:
        if (dx_right <= dy_top) {
            obj->x = push_left;
        }
        if (dx_right >= dy_top) {
            obj->y = push_down;
        }
        break;
    case 3:
        obj->y = push_down;
        break;
    case 4:
        if (dx_left <= dy_bot) {
            obj->x = push_right;
        }
        if (dx_left >= dy_bot) {
            obj->y = push_up;
        }
        break;
    case 5:
        obj->x = push_right;
        break;
    case 7:
        obj->x = push_right;
        obj->y = push_down;
        break;
    case 8:
        if (dx_right <= dy_bot) {
            obj->x = push_left;
        }
        if (dx_right >= dy_bot) {
            obj->y = push_up;
        }
        break;
    case 10:
        obj->x = push_left;
        break;
    case 11:
        obj->x = push_left;
        obj->y = push_down;
        break;
    case 12:
        obj->y = push_up;
        break;
    case 13:
        obj->x = push_right;
        obj->y = push_up;
        break;
    case 14:
        obj->x = push_left;
        obj->y = push_up;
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

    cx = (s16)((s32)(p[7] - G_060A1458 + 0x8000) >> 16);
    cy = (s16)((s32)(p[8] - G_060A145C + 0x8000) >> 16);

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
u16 FUN_0600ca66(u32 obj, u16 start, s16 step)
{
    s32 half = step;
    u16 d = (u16)(half < 0 ? -half : half);
    u16 alt = (u16)(-(s32)d);
    u16 pos = start;

    while (FUN_0600c4d8(obj, pos, 1) != 0) {
        alt -= d;
        if (alt < d)
            return start;
        pos += step;
    }
    return pos;
}

/* @func 0x0600CAC8 DECOMPILED */
void FUN_0600cac8(u32 a, s16 b, u32 c)
{
    u32 base, t, r5, bias;

    base = FUN_0600c338(G_060A481C);
    t = base + b;
    r5 = 0xC000;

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
        break;
    }

    if ((s32)((u16)r5 - (u16)t) < 0)
        bias = (u32)-(s32)bias;

    FUN_0600ca66(a, r5, bias);
}

static s32 FUN_0600cb40(register u8 *a, register u8 *b);

/* @func 0x0600CB32 DECOMPILED */
s32 FUN_0600cb32(u8 *arg)
{
    return FUN_0600cb40((u8 *)G_060A481C, arg);
}

static s32 FUN_0600cb40(register u8 *a, register u8 *b)
{
    return FUN_0600cb56(*(s32 *)(a + 0x1C), *(s32 *)(a + 0x20),
                        *(s32 *)(b + 0x1C), *(s32 *)(b + 0x20));
}

/* @func 0x0600CB56 DECOMPILED */
s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 dx = (x1 - x0 + 0x8000) >> 16;
    s32 dy = (y1 - y0 + 0x8000) >> 16;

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
