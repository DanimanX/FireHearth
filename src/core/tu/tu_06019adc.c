/* Translation unit tu_06019adc (0x06019ADC..0x06019E6C, 912 bytes) */
#include "sh2.h"

extern void FUN_060b1b94(void);
extern void FUN_0600c34e(void);
extern void FUN_0600cb56(void);
extern void FUN_0600d194(void);
extern void FUN_0600d01c(void);
extern void FUN_06017d86(void);
extern void FUN_0600d14e(void);

#define G_060A4816 (*(volatile s16 *)0x060A4816)
#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060A481C (*(u8 **)0x060A481C)
#define G_060A4858 (*(volatile u8 *)0x060A4858)
#define G_0609AB0B (*(volatile u8 *)0x0609AB0B)
#define G_060BFBBC (*(volatile u16 *)0x060BFBBC)
#define SIN_TABLE  ((const s32 *)0x06056AF0)
#define DIR_TABLE  ((const u16 *)0x06058150)

/* @func 0x06019ADC DECOMPILED */
void FUN_06019adc(u8 *obj)
{
    u8 *target;
    u16 angle;
    u16 cos_angle;
    s32 tx;
    s32 ty;
    s32 ox;
    s32 oy;
    s32 px;
    s32 py;
    const s32 *sin_tbl;

    target = G_060A481C;
    angle = *(const u16 *)(0x0605DBCAUL + ((u32)(*(u8 *)(target + 24)) << 1));
    if (*(s8 *)(obj + 250) == 2) {
        angle = (u16)(angle - 10922);
    }

    tx = *(s32 *)(target + 28);
    ty = *(s32 *)(target + 32);
    ox = *(s32 *)(obj + 28);
    oy = *(s32 *)(obj + 32);

    sin_tbl = SIN_TABLE;
    px = tx + ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(0x00200000L, sin_tbl[angle >> 6]);
    *(s32 *)(obj + 264) = px;

    cos_angle = (u16)(16384 - angle);
    py = ty + ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(0x00200000L, -sin_tbl[cos_angle >> 6]);
    *(s32 *)(obj + 268) = py;

    *(s16 *)(obj + 282) = (s16)((s32 (*)(s32, s32, s32, s32))(void *)FUN_0600c34e)(
        px, py, *(s32 *)(obj + 28), *(s32 *)(obj + 32));
    *(s32 *)(obj + 272) = ((s32 (*)(s32, s32, s32, s32))(void *)FUN_0600cb56)(tx, ty, ox, oy);
    *(s32 *)(obj + 276) = ((s32 (*)(s32, s32, s32, s32))(void *)FUN_0600cb56)(ox, oy, px, py);
    *(s16 *)(obj + 280) = (s16)((s32 (*)(s32, s32, s32, s32))(void *)FUN_0600cb56)(tx, ty, px, py);
}

/* @func 0x06019BAE DECOMPILED */
void FUN_06019bae(u8 *ent)
{
    s32 vy;
    s32 vx;
    s8 state;
    s32 dir;

    state = *(s8 *)(ent + 12);
    switch (state) {
    case 4:
    case 5:
    case 6:
        vx = 0x2666;
        vy = 0x2666;
        break;
    case 8:
        vx = 0;
        vy = 0;
        break;
    case 16:
        vx = 0x9998;
        vy = 0x9998;
        break;
    default:
        vx = 0x4CCC;
        vy = 0x4CCC;
        break;
    }

    if (*(s8 *)(ent + 12) != 16) {
        dir = ((s32 (*)(s16))(void *)FUN_0600d194)(G_060A4816);
        ((void (*)(s32 *, s32 *, s32, s32, s32))(void *)FUN_0600d01c)(&vx, &vy, dir, 1, 0);
    } else if ((G_060A4818 & G_060BFBBC) != 0) {
        ((void (*)(s32 *, s32 *, s32, s32, s32))(void *)FUN_0600d01c)(
            &vx, &vy, (s32)*(s8 *)(ent + 24), 1, 0);
    } else {
        vy = 0;
        vx = 0;
    }

    *(s32 *)(ent + 52) += vx;
    *(s32 *)(ent + 56) += vy;
}

/* @func 0x06019C88 DECOMPILED */
void FUN_06019c88(u8 *obj)
{
    s32 spd_x;
    s32 spd_z;
    u16 angle;
    u16 cos_angle;
    s8 idx;
    u32 tile;

    if (G_060A4858 != 0) {
        return;
    }

    if (*(s32 *)(obj + 276) < 32) {
        spd_x = 0;
        spd_z = 0;
    } else {
        spd_x = 0x4CCC;
        spd_z = 0x4CCC;
    }

    if (G_0609AB0B == 0) {
        angle = *(u16 *)(obj + 282);
        *(s32 *)(obj + 52) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            -SIN_TABLE[cos_angle >> 6], spd_z);
        return;
    }

    idx = *(s8 *)(obj + 250);
    tile = (*(u32 *)(0x0609AB34u + (s32)(s8)(idx * 36))) & 0x7Fu;
    if (((s32 (*)(u32))(void *)FUN_06017d86)(tile) != 0) {
        angle = DIR_TABLE[tile & 7u];
        spd_x += 0x0000CCCC;
        spd_z += 0x0000CCCC;
        *(s32 *)(obj + 52) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            -SIN_TABLE[cos_angle >> 6], spd_z);
    } else {
        angle = *(u16 *)(obj + 282);
        *(s32 *)(obj + 52) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += ((s32 (*)(s32, s32))(void *)FUN_060b1b94)(
            -SIN_TABLE[cos_angle >> 6], spd_z);
    }
}

/* @func 0x06019DD8 DECOMPILED */
void FUN_06019dd8(u8 *obj)
{
    u32 d[2];
    u32 step;
    u32 ret;

    switch (*(u8 *)(obj + 12)) {
    case 3:
        step = 0x1999;
        break;
    case 4:
    case 5:
    case 6:
    case 8:
        step = 0;
        break;
    case 16:
        step = 0x0666;
        break;
    default:
        step = 0x2666;
        break;
    }

    d[0] = step;
    d[1] = step;

    ret = (u32)((s32 (*)(u32, u32))(void *)FUN_0600d14e)(
        *(u32 *)(obj + 40), *(u32 *)(obj + 44));
    ((void (*)(u32 *, u32 *, u32, u32))(void *)FUN_0600d01c)(&d[1], &d[0], ret, 1);

    *(u32 *)(obj + 52) += d[1];
    *(u32 *)(obj + 56) += d[0];
}
