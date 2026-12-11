/* Translation unit tu_0600b500 (0x0600B500..0x0600C024, 15 functions) */
#include "sh2.h"

extern s32  FUN_0600ad84(s32 id);
extern s32  FUN_0600ada4(s32 id);
extern s32  FUN_0600adb8(s32 id);
extern s32  FUN_0600adca(s32 id);
extern s32  FUN_0600c05c(u8 *obj);
extern void FUN_060b0514(s32 prio, s16 a1, s16 a2, s16 a3, s32 id, s16 *pos, u32 color);
extern void FUN_060b0940(s32 prio, s16 a1, s16 a2, s16 a3, s32 id, s16 *pts, u32 color);
extern s32  FUN_060b1b94(s32 a, s32 b);
extern s32  FUN_060b1bc4(u32 x);
extern s32  FUN_060b1c0c(s32 a);

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} vec3_t;

typedef struct {
    u8     pad00[0x08];
    vec3_t pos;          /* 0x08 */
    u8     pad14[0x30];
    s16   *spr_list;     /* 0x44 (68) */
    u8     pad48[0x04];
    s8     f4c;          /* 0x4C (76) */
    u8     pad4d[0x1F];
    u16    flags6c;      /* 0x6C (108) */
    u16    flags6e;      /* 0x6E (110) */
    s16    base_id;      /* 0x70 (112) */
    s8     f72;          /* 0x72 (114) */
    u8     pad73[0x11];
    s8     f84;          /* 0x84 (132) */
    u8     pad85[0x07];
    s8     f8c;          /* 0x8C (140) */
    s8     f8d;          /* 0x8D (141) */
    s8     f8e;          /* 0x8E (142) */
    u8     f8f;          /* 0x8F (143) */
    s8     f90;          /* 0x90 (144) */
    u8     f91;          /* 0x91 (145) */
    s16    angle;        /* 0x92 (146) */
    s16    rot_x;        /* 0x94 (148) */
    s16    rot_y;        /* 0x96 (150) */
    s16    piv_x;        /* 0x98 (152) */
    s16    piv_y;        /* 0x9A (154) */
    s32    scale_x;      /* 0x9C (156) */
    s32    scale_y;      /* 0xA0 (160) */
    u8     padA4[0x08];
    u8    *fAC;          /* 0xAC (172) */
} obj_t;

typedef struct {
    s16 x;
    s16 y;
    s16 id;
    s16 attr;
} spr_t;

/* Forward declarations for intra-TU calls */
void FUN_0600b500(s16 *out, obj_t *obj, s16 *spr, s16 char_id);
void FUN_0600b642(s16 *out, obj_t *rec, s16 *spr, s16 char_id);
s32  FUN_0600b7c0(obj_t *obj, s16 *ofs, s16 base_x, s16 base_y, s16 a4);
void FUN_0600b8a6(obj_t *obj, s16 *ofs, s16 base_x, s16 base_y, s16 a4);
s32  FUN_0600bacc(obj_t *obj, s16 *ofs, s32 base_x, s32 base_y, s16 a4);
void FUN_0600bd92(s16 *out_x, s16 *out_y, s32 x0, s32 y0,
                  s32 x1, s32 y1, s32 cx, s32 cy,
                  s32 tx, s32 ty, u16 angle);
s32  FUN_0600be9c(s32 a, s32 b, s32 c, s32 d);
s32  FUN_0600beec(s16 *e);
void FUN_0600bf1c(s32 *out_x, s32 *out_y, vec3_t *src);
void FUN_0600bf50(s16 *out_x, s16 *out_y, vec3_t *v);
void FUN_0600bf82(s32 *out_x, s32 *out_y, vec3_t *p);
void FUN_0600bfa2(s16 *a, s16 *b, vec3_t *p);
void FUN_0600bfd6(s32 *p1, s32 *p2, s32 a3, s32 a4, u32 a5);

/* @func 0x0600B500 DECOMPILED */
void FUN_0600b500(s16 *out, obj_t *obj, s16 *spr_p, s16 char_id)
{
    spr_t *spr = (spr_t *)spr_p;
    u16 ctrl;
    s32 id;
    s32 mode;
    s32 col;
    u32 pmod;
    s32 col_out;
    s32 pal_idx;
    s8 flag114;
    u8 *pal_tbl;
    u8 b145;
    s8 b144;
    s8 b142;

    ctrl = (u16)(((spr->attr & 15) << 4) ^ ((s32)obj->f8c << 4));

    if (char_id == -1) {
        id = (s32)obj->base_id + (spr->id & 0x7FFF);
    } else {
        id = (s32)char_id;
    }

    mode = FUN_0600adb8(id);

    if (obj->fAC != 0) {
        pal_idx = ((s32)spr->attr & 0xFF00) >> 8;
        flag114 = obj->f72;
        if (flag114 >= 0) {
            pal_tbl = *(u8 **)(obj->fAC + 20);
            col = *(s16 *)(pal_tbl + (pal_idx << 3));
        } else {
            col = flag114 & 127;
        }
        col = (col << 4) & 0x03F0;
    } else {
        col = FUN_0600adca(id);
    }

    b145 = obj->f91;
    pmod = (((u32)b145 & 0xE0) << 8) | (u32)mode | 0x0080;

    if ((u16)mode == 8 || (u16)mode == 40) {
        pmod |= ((u32)b145 & 3);
        col_out = col;
    } else {
        b144 = obj->f90;
        b142 = obj->f8e;
        switch (obj->f8d) {
        case 0:
            col_out = (((s32)b142 | (s32)b144) << 8) | col;
            break;
        case 1:
            col_out = (((s32)b142 | (s32)b144) << 8) | 0x02B0;
            break;
        case 2:
            pmod |= 0x8000;
            col_out = ((s32)b142 | (s32)b144) << 8;
            break;
        default:
            col_out = (s32)b144;
            break;
        }
    }

    out[0] = (s16)ctrl;
    out[1] = (s16)pmod;
    out[2] = (s16)col_out;
    out[3] = (s16)id;
}

/* @func 0x0600B642 DECOMPILED */
void FUN_0600b642(s16 *out, obj_t *r, s16 *spr, s16 char_id)
{
    u8 b8c = (u8)r->f8c;
    u8 b8d;
    u8 b8e;
    u8 b90;

    if ((r->flags6c & 0x10) == 0) {
        r->f8c = (s8)((u8)r->f8c ^ 2);
    }
    b8d = (u8)r->f8d;
    r->f8d = 1;
    b8e = (u8)r->f8e;
    r->f8e = (s8)r->f8f;
    b90 = (u8)r->f90;
    r->f90 = 0;
    FUN_0600b500(out, r, spr, char_id);
    r->f8c = (s8)b8c;
    r->f8d = (s8)b8d;
    r->f8e = (s8)b8e;
    r->f90 = (s8)b90;
}

/* @func 0x0600B6B4 DECOMPILED */
void FUN_0600b6b4(obj_t *ent)
{
    s16 *item;
    u16  flags;
    u16  do_a;
    u16  do_b;
    s16  a0;
    s16  a1;
    s16  b0;
    s16  b1;
    u32  hit_mask;

    item = ent->spr_list;
    flags = ent->flags6c;
    do_a = (u16)(!((flags & 1) ? 1 : 0));
    do_b = (u16)(!((flags & 4) ? 1 : 0));

    if (do_a != 0) {
        FUN_0600bf50(&a0, &a1, &ent->pos);
    }
    if (do_b != 0) {
        FUN_0600bfa2(&b0, &b1, &ent->pos);
    }

    hit_mask = 0;
    for (;;) {
        if (do_a != 0) {
            hit_mask |= (u32)FUN_0600b7c0(ent, item, a0, a1, -1);
        }

        if (do_b != 0
            && ((item[3] & 16) == 0)
            && !((ent->flags6e & 4) ? 1 : 0)) {
            FUN_0600b8a6(ent, item, b0, b1, -1);
        }

        if (item[2] < 0) {
            break;
        }
        item += 4;
    }

    if (hit_mask != 0) {
        ent->flags6e |= 2;
    } else {
        ent->flags6e &= (u16)0xFFFD;
    }
}

/* @func 0x0600B7C0 DECOMPILED */
s32 FUN_0600b7c0(obj_t *obj, s16 *ofs, s16 base_x, s16 base_y, s16 a4)
{
    s16 info[4];
    s16 pos[2];
    s32 cmd;
    s32 id;
    s32 w;
    s32 h;
    s32 vis;

    cmd = FUN_0600c05c((u8 *)obj);
    FUN_0600b500(info, obj, ofs, a4);
    id = (s32)info[3];
    w = FUN_0600ad84(id);
    h = FUN_0600ada4(id);

    if ((obj->f8c & 1) != 0) {
        pos[0] = (s16)(base_x - ofs[0] - w);
    } else {
        pos[0] = (s16)(base_x + ofs[0]);
    }

    if ((obj->f8c & 2) != 0) {
        pos[1] = (s16)(base_y - ofs[1] - h);
    } else {
        pos[1] = (s16)(base_y + ofs[1]);
    }

    base_y = pos[1];
    base_x = pos[0];
    vis = FUN_0600be9c(base_x, base_y, base_x + w, base_y + h);
    if (vis != 0 && (obj->flags6e & 4) == 0) {
        FUN_060b0514(cmd, info[0], info[1], info[2], id, pos, 0x0000FFFF);
        *(s16 *)0x060A1444 = (s16)(*(s16 *)0x060A1444 + 1);
    }
    return vis;
}

typedef struct {
    s16 x;
    s16 y;
} pt_s16_t;

/* @func 0x0600B8A6 DECOMPILED */
void FUN_0600b8a6(obj_t *obj, s16 *ofs, s16 base_x, s16 base_y, s16 a4)
{
    s16 info[4];
    pt_s16_t pts[4];
    s32 id;
    s32 width;
    u16 height;
    s32 x0;

    FUN_0600b642(info, obj, ofs, a4);
    id = (s32)info[3];
    width = FUN_0600ad84(id);
    height = (u16)FUN_0600ada4(id);

    x0 = (s32)base_x + (s32)ofs[0];
    if ((obj->flags6c & 16) == 0) {
        pts[0].x = (s16)x0;
        pts[0].y = (s16)((s32)base_y - ((s32)height + (s32)ofs[1]) / 3 + (s32)obj->f84);
        pts[1].x = (s16)(pts[0].x + width);
        pts[1].y = pts[0].y;
        pts[2].x = pts[1].x;
        pts[2].y = (s16)((s32)pts[1].y + (s32)height / 3);
        pts[3].x = pts[0].x;
    } else {
        pts[0].x = (s16)x0;
        pts[0].y = (s16)((s32)base_y + (s32)ofs[1] / 3 - (s32)obj->f84);
        pts[1].x = (s16)(pts[0].x + width);
        pts[1].y = pts[0].y;
        pts[2].x = pts[1].x;
        pts[2].y = (s16)((s32)pts[1].y + (s32)height / 3);
        pts[3].x = pts[0].x;
    }
    pts[3].y = pts[2].y;

    FUN_060b0940((obj->f4c == 1) ? 479 : 1,
                 info[0], info[1], info[2], id, (s16 *)pts, 0x0000FFFF);
    *(s16 *)0x060A1444 = (s16)(*(s16 *)0x060A1444 + 1);
}

/* @func 0x0600BA06 DECOMPILED */
void FUN_0600ba06(obj_t *obj)
{
    s16 *entry;
    u16 flags;
    u16 do_a;
    u16 do_b;
    s32 a0;
    s32 a1;
    s32 b0;
    s32 b1;
    u32 acc;

    entry = obj->spr_list;
    flags = obj->flags6c;
    do_a = (u16)(!((flags & 1u) ? 1 : 0));
    do_b = (u16)(!((flags & 4u) ? 1 : 0));

    if (do_a != 0) {
        FUN_0600bf1c(&a0, &a1, &obj->pos);
    }
    if (do_b != 0) {
        FUN_0600bf82(&b0, &b1, &obj->pos);
    }

    acc = 0;
    for (;;) {
        if (do_a != 0) {
            acc |= (u32)FUN_0600bacc(obj, entry, a0, a1, -1);
        }
        if (entry[2] < 0) {
            break;
        }
        entry += 4;
    }

    if (acc != 0) {
        obj->flags6e |= 2u;
    } else {
        obj->flags6e &= (u16)0xFFFDu;
    }
}

/* @func 0x0600BACC DECOMPILED */
s32 FUN_0600bacc(obj_t *obj, s16 *ofs, s32 base_x, s32 base_y, s16 a4)
{
    s16 info[4];
    s16 pts[8];
    s32 draw_prio;
    s32 id;
    s32 ox_fp;
    s32 oy_fp;
    s32 w_fp;
    s32 h_fp;
    u8 *cam;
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

    draw_prio = FUN_0600c05c((u8 *)obj);
    FUN_0600b500(info, obj, ofs, a4);

    id = (s32)info[3];
    ox_fp = (s32)ofs[0] << 16;
    oy_fp = (s32)ofs[1] << 16;
    w_fp = (s32)(u16)FUN_0600ad84(id) << 16;
    h_fp = (s32)(u16)FUN_0600ada4(id) << 16;

    cam = (u8 *)0x060A1434;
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

    flip = obj->f8c;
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

    piv_x = ((s32)obj->piv_x << 16) + base_x;
    piv_y = ((s32)obj->piv_y << 16) + base_y;
    rot_x = ((s32)obj->rot_x << 16) + base_x;
    rot_y = ((s32)obj->rot_y << 16) + base_y;

    scale_x = obj->scale_x;
    if (scale_x == 0) {
        scale_x = 0x00010000;
    }
    scale_y = obj->scale_y;
    if (scale_y == 0) {
        scale_y = 0x00010000;
    }
    angle = obj->angle;

    FUN_0600bd92(&pts[0], &pts[1], x0_fp, y0_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, (u16)angle);
    FUN_0600bd92(&pts[2], &pts[3], x1_fp, y0_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, (u16)angle);
    FUN_0600bd92(&pts[4], &pts[5], x1_fp, y1_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, (u16)angle);
    FUN_0600bd92(&pts[6], &pts[7], x0_fp, y1_fp, piv_x, piv_y, rot_x, rot_y, scale_x, scale_y, (u16)angle);

    if ((u16)angle != 0) {
        vis = FUN_0600beec(pts);
    } else {
        vis = FUN_0600be9c(pts[0], pts[1], pts[4], pts[5]);
    }

    if (vis != 0 && (obj->flags6e & 4) == 0) {
        FUN_060b0940(draw_prio, info[0], info[1], info[2], (s32)info[3], pts, 0x0000FFFF);
        *(s16 *)0x060A1444 = (s16)(*(s16 *)0x060A1444 + 1);
    }

    return vis;
}

/* @func 0x0600BD92 DECOMPILED */
void FUN_0600bd92(s16 *out_x, s16 *out_y, s32 x0, s32 y0,
                  s32 x1, s32 y1, s32 cx, s32 cy,
                  s32 tx, s32 ty, u16 angle)
{
    const s32 *sin_tbl = (const s32 *)0x06056AF0;
    s32 sin_a;
    s32 cos_a;
    s32 inv_tx;
    s32 inv_ty;
    s32 px;
    s32 py;
    s32 ox;
    s32 oy;
    s32 dx;
    s32 dy;
    s32 rx;
    s32 ry;

    sin_a = sin_tbl[(u32)angle >> 6];
    cos_a = sin_tbl[(u32)(u16)(0x4000U - angle) >> 6];

    inv_tx = 0x00010000 - tx;
    px = FUN_060b1b94(tx, x0) + FUN_060b1b94(x1, inv_tx);

    inv_ty = 0x00010000 - ty;
    py = FUN_060b1b94(ty, y0) + FUN_060b1b94(y1, inv_ty);

    ox = FUN_060b1b94(tx, cx) + FUN_060b1b94(x1, inv_tx);
    oy = FUN_060b1b94(ty, cy) + FUN_060b1b94(y1, inv_ty);

    dx = px - ox;
    dy = py - oy;

    rx = FUN_060b1b94(dx, cos_a) - FUN_060b1b94(dy, sin_a) + ox;
    ry = FUN_060b1b94(dx, sin_a) + FUN_060b1b94(dy, cos_a) + oy;

    *out_x = (s16)((u32)(rx + 0x00008000) >> 16);
    *out_y = (s16)((u32)(ry + 0x00008000) >> 16);
}

/* @func 0x0600BE9C DECOMPILED */
s32 FUN_0600be9c(s32 a, s32 b, s32 c, s32 d)
{
    if ((s16)c < 0)
        return 0;
    if ((s16)a > 0x0140)
        return 0;
    if ((s16)d < 0)
        return 0;
    if ((s16)b > 0x00E0)
        return 0;
    return 1;
}

/* @func 0x0600BEEC DECOMPILED */
s32 FUN_0600beec(s16 *e)
{
    s32 i;

    for (i = 0; i < 4; i++, e += 2) {
        if (e[0] > 0 && e[0] < 0x0140 && e[1] > 0 && e[1] < 0x00E0)
            return 1;
    }
    return 0;
}

/* @func 0x0600BF1C DECOMPILED */
void FUN_0600bf1c(s32 *out_x, s32 *out_y, vec3_t *src)
{
    u32 *cam = (u32 *)0x060A1458;
    s32 d0 = (s32)(src->x - (cam[0] & 0xFFFF0000u));
    s32 d1 = (s32)(src->y - (cam[1] & 0xFFFF0000u));

    FUN_0600bfd6(out_x, out_y, d0, d1, src->z);
}

/* @func 0x0600BF50 DECOMPILED */
void FUN_0600bf50(s16 *out_x, s16 *out_y, vec3_t *v)
{
    s32 a;
    s32 b;

    FUN_0600bf1c(&a, &b, v);
    *out_x = (s16)(((u32)a + 0x8000u) >> 16);
    *out_y = (s16)(((u32)b + 0x8000u) >> 16);
}

/* @func 0x0600BF82 DECOMPILED */
void FUN_0600bf82(s32 *out_x, s32 *out_y, vec3_t *p)
{
    u32 saved = p->z;

    p->z = 0;
    FUN_0600bf1c(out_x, out_y, p);
    p->z = saved;
}

/* @func 0x0600BFA2 DECOMPILED */
void FUN_0600bfa2(s16 *a, s16 *b, vec3_t *p)
{
    s32 v0;
    s32 v1;

    FUN_0600bf82(&v0, &v1, p);
    *a = (s16)FUN_060b1bc4((u32)v0);
    *b = (s16)FUN_060b1bc4((u32)v1);
}

/* @func 0x0600BFD6 DECOMPILED */
void FUN_0600bfd6(s32 *p1, s32 *p2, s32 a3, s32 a4, u32 a5)
{
    s32 scale;

    *p1 = a3;
    scale = FUN_060b1c0c(0x002D0000);
    *p2 = a4 - FUN_060b1b94((s32)a5, scale);
}
