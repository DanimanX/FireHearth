/* Translation unit tu_0600b0a8 (0x0600B0A8..0x0600B500, 1112 bytes)
 *
 * Hitbox collision check, 16.16 fixed-point scale/lerp helpers, screen
 * range culling, physics integration, 3-vector copy/zero helpers, and
 * unlisted gap helpers at 0x0600B3DC, 0x0600B41C, 0x0600B440.
 */
#include "sh2.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 px;
    s32 py;
    s32 pz;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 ax;
    s32 ay;
    s32 az;
    u8  pad2c[82];
    s8  f7e;
} Obj_0600b3ec;

extern void FUN_0600bf50(s16 *out_x, s16 *out_y, u8 *pos);
extern s32  FUN_060b1bbc(s16 value);
extern s32  FUN_060b1b94(s32 a, s32 b);
extern s32  FUN_060b1bc4(s32 v);
extern void FUN_0602bace(u8 *obj);
extern void FUN_0600ba06(u8 *obj);
extern void FUN_0600b6b4(u8 *obj);
extern void FUN_060ac9d8(u32 a, s32 b, s32 c);
extern void FUN_0600c128(u8 *obj);

s16  FUN_0600b2ac(s16 v1, s16 v2, s32 t);
s16  FUN_0600b302(s16 v, s32 t);
void FUN_0600b3ec(Obj_0600b3ec *p);
void FUN_0600b41c(u32 *v, u32 x, u32 y, u32 z);

/* ROM 0x0600B0A8 */
// @func 0x0600B0A8 DECOMPILED
s32 FUN_0600b0a8(u8 *a, u8 *b)
{
    s16 id;
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    s32 a_sx;
    s32 a_sy;
    s32 b_sx;
    s32 b_sy;
    s16 *box_a;
    s16 *box_b;
    s16 ax0;
    s16 ax1;
    s16 ay0;
    s16 ay1;
    s16 bx0;
    s16 bx1;
    s16 by0;
    s16 by1;

    id = *(s16 *)a;
    if (*(s16 *)(a + 72) == 4 &&
        (id == 201 || id == 202 || id == 211 || id == 212 || id == 221)) {
        if (*(s8 *)0x060A1451 != 0 && *(s8 *)(a + 76) != *(s8 *)(b + 76)) {
            return 0;
        }
    } else {
        if (*(s8 *)0x060A1450 != 0 && *(s8 *)(a + 76) != *(s8 *)(b + 76)) {
            return 0;
        }
    }

    FUN_0600bf50(&ax, &ay, a + 8);
    FUN_0600bf50(&bx, &by, b + 8);

    a_sx = ((*(u16 *)(a + 108) & 0x0040U) != 0) ? *(s32 *)(a + 156) : 0;
    a_sy = ((*(u16 *)(a + 108) & 0x0040U) != 0) ? *(s32 *)(a + 160) : 0;

    box_a = *(s16 **)(a + 80);
    while (box_a != (s16 *)0 && box_a[1] != 0) {
        ax0 = (s16)(ax + FUN_0600b2ac(*(s16 *)(a + 152), box_a[0], a_sx));
        ax1 = (s16)(ax0 + FUN_0600b302(box_a[1], a_sx) + 1);
        ay0 = (s16)(ay + FUN_0600b2ac(*(s16 *)(a + 154), box_a[2], a_sy));
        ay1 = (s16)(ay0 + FUN_0600b302(box_a[3], a_sy) + 1);

        box_b = *(s16 **)(b + 84);
        while (box_b != (s16 *)0 && box_b[1] != 0) {
            b_sx = ((*(u16 *)(b + 108) & 0x0040U) != 0) ? *(s32 *)(b + 156) : 0;
            b_sy = ((*(u16 *)(b + 108) & 0x0040U) != 0) ? *(s32 *)(b + 160) : 0;

            bx0 = (s16)(bx + FUN_0600b2ac(*(s16 *)(b + 152), box_b[0], b_sx));
            bx1 = (s16)(bx0 + FUN_0600b302(box_b[1], b_sx) + 1);
            by0 = (s16)(by + FUN_0600b2ac(*(s16 *)(b + 154), box_b[2], b_sy));
            by1 = (s16)(by0 + FUN_0600b302(box_b[3], b_sy) + 1);

            if (bx1 >= ax0 && ax1 >= bx0 && by1 >= ay0 && ay1 >= by0) {
                return 1;
            }
            box_b += 4;
        }
        box_a += 4;
    }

    return 0;
}

/* ROM 0x0600B2AC */
// @func 0x0600B2AC DECOMPILED
s16 FUN_0600b2ac(s16 v1, s16 v2, s32 t)
{
    s32 sum;

    if (t == 0) {
        return v2;
    }

    sum = FUN_060b1b94(FUN_060b1bbc(v2), t);
    sum += FUN_060b1b94(FUN_060b1bbc(v1), 0x00010000 - t);
    return (s16)((u32)(sum + 0x00008000) >> 16);
}

/* ROM 0x0600B302 */
// @func 0x0600B302 DECOMPILED
s16 FUN_0600b302(s16 v, s32 t)
{
    s32 sum;

    if (t == 0) {
        return v;
    }

    sum = FUN_060b1b94(FUN_060b1bbc(v), t);
    sum += FUN_060b1b94(0x00010000, t);
    return (s16)((u32)(sum - 0x00008000) >> 16);
}

/* ROM 0x0600B344 */
// @func 0x0600B344 DECOMPILED
s32 FUN_0600b344(u8 *p)
{
    s16 dx;
    s16 dy;
    s32 *cam = (s32 *)0x060A1458;

    *(u16 *)(p + 110) &= 0xFFFEu;

    dx = (s16)FUN_060b1bc4(*(s32 *)(p + 8) - cam[0]);
    dy = (s16)FUN_060b1bc4(*(s32 *)(p + 12) - cam[1]);

    if (dx < -128) {
        return 0;
    }
    if (dx > 0x01C0) {
        return 0;
    }
    if (dy < -128) {
        return 0;
    }
    if (dy > 0x0160) {
        return 0;
    }

    *(u16 *)(p + 110) |= 1;
    return 1;
}

/* ROM 0x0600B3D4 */
// @func 0x0600B3D4 DECOMPILED
void FUN_0600b3d4(void)
{
    *(u16 *)0x060A1432 = 0;
}

/* ROM 0x0600B3DC (unlisted empty helper in symbols.txt) */
void FUN_0600b3dc(void)
{
}

/* ROM 0x0600B3E0 */
// @func 0x0600B3E0 DECOMPILED
void FUN_0600b3e0(Obj_0600b3ec *p)
{
    if (p->f7e == 0) {
        FUN_0600b3ec(p);
    }
}

/* ROM 0x0600B3EC */
// @func 0x0600B3EC DECOMPILED
void FUN_0600b3ec(Obj_0600b3ec *p)
{
    s32 vx = p->vx + p->ax;
    s32 vy;
    s32 vz;

    p->vx = vx;
    vy = p->vy + p->ay;
    p->vy = vy;
    vz = p->vz + p->az;
    p->vz = vz;
    p->px += vx;
    p->py += vy;
    p->pz += vz;
}

/* ROM 0x0600B41C (unlisted helper in symbols.txt) */
void FUN_0600b41c(u32 *v, u32 x, u32 y, u32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* ROM 0x0600B424 */
// @func 0x0600B424 MATCHING
void FUN_0600b424(u32 d, u32 s)
{
    *(volatile u32 *)(d + 0x0) = *(volatile u32 *)(s + 0x0);
    *(volatile u32 *)(d + 0x4) = *(volatile u32 *)(s + 0x4);
    *(volatile u32 *)(d + 0x8) = *(volatile u32 *)(s + 0x8);
}

/* ROM 0x0600B432 */
// @func 0x0600B432 DECOMPILED
void FUN_0600b432(u32 *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

/* ROM 0x0600B440 (unlisted helper in symbols.txt) */
void FUN_0600b440(u8 *obj)
{
    u16 flags;
    s16 state;

    if ((*(u16 *)(obj + 108) & 8) == 0) {
        FUN_0602bace(obj);
    }
    state = *(s16 *)(obj + 62);
    if (state == -3 || state == -1) {
        return;
    }
    flags = *(u16 *)(obj + 108);
    if ((flags & 0x40) || (flags & 0x80) ||
        *(s32 *)0x060A143C != 0 || *(s32 *)0x060A1440 != 0) {
        FUN_0600ba06(obj);
    } else {
        FUN_0600b6b4(obj);
    }
    if (*(s8 *)0x060A48C2 == 3) {
        if (*(s8 *)0x0609AA8C == 0) {
            FUN_060ac9d8(0xFF3C, 4, 4);
            *(s8 *)0x0609AA8C = 1;
        }
    } else {
        if (*(s8 *)0x0609AA8C == 1) {
            FUN_060ac9d8(0xFF3C, 0, 0);
            *(s8 *)0x0609AA8C = 0;
        }
        return;
    }
    FUN_0600c128(obj);
}
