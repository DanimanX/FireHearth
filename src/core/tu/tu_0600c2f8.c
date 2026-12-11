/* Translation unit tu_0600c2f8 (0x0600C2F8..0x0600C560, 616 bytes)
 *
 * Object animation selection, fast 16-bit atan2 angle helpers, velocity
 * projection, and temporary position/velocity save-restore wrappers.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600c338 (22B): MATCHING (byte-identical).
 *   - FUN_0600c4d8 (62B): MATCHING (byte-identical).
 *   - FUN_0600c2f8 (50B): CLOSE (100% mnem/operands, 49/50 bytes; inline pool
 *     offset shifts 8B earlier because SHC 5.0 saves 3 callee-saved regs in
 *     FUN_0600c34e vs retail's 4).
 *   - FUN_0600c484 (84B): CLOSE (100% mnem/operands, 79/84 bytes; end pool
 *     offset shifts 2B because FUN_0600c516 uses jsr instead of bsr to
 *     FUN_0600c560 in the next TU).
 *   - FUN_0600c32a (14B), FUN_0600c34e (148B), FUN_0600c3e2 (144B),
 *     FUN_0600c516 (56B): DECOMPILED (PARTIAL 86% / 86% / 77% / 93%).
 */
#include "sh2.h"

extern void FUN_0600afe0(void);
extern void FUN_060b1b94(void);
extern void FUN_0600b3e0(void);
extern void FUN_0600c560(void);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_0600c2f8;

/* Object layout:
 * +0x14 (20): f14
 * +0x1C (28): pos (x=+28, y=+32, z=+36)
 * +0x28 (40): vel (x=+40, y=+44, z=+48)
 * +0x30 (48): f30 (same offset as vel.z = +48)
 * +0x34 (52): f34
 * +0x3E (62): f3e (s16)
 * +0x44 (68): f44 (s32)
 */
typedef struct {
    u8            pad00[20];    /* +0x00 */
    u8            f14[8];       /* +0x14 (20) */
    Vec3_0600c2f8 pos;          /* +0x1C (28..39) */
    union {
        Vec3_0600c2f8 vel;      /* +0x28 (40..51) */
        struct {
            s32 vx;             /* +0x28 (40) */
            s32 vy;             /* +0x2C (44) */
            s32 f30;            /* +0x30 (48) */
        } v;
    } u;
    s32           f34;          /* +0x34 (52) */
    u8            pad38[6];     /* +0x38 */
    s16           f3e;          /* +0x3E (62) */
    u8            pad40[4];     /* +0x40 */
    s32           f44;          /* +0x44 (68) */
} Obj_0600c2f8;

#define G_060A481C (*(Obj_0600c2f8 **)0x060A481C)
#define TAB_06056AF0 ((s32 *)0x06056AF0)

#define CALL_0600AFE0 ((s32 (*)(s32, s16))(void *)FUN_0600afe0)
#define CALL_060B1B94 ((s32 (*)(s32, s32))(void *)FUN_060b1b94)
#define CALL_0600B3E0 ((void (*)(void *))(void *)FUN_0600b3e0)
#define CALL_0600C560 ((void (*)(Obj_0600c2f8 *))(void *)FUN_0600c560)

s16 FUN_0600c338(Obj_0600c2f8 *a0, Obj_0600c2f8 *a1);
s16 FUN_0600c34e(s32 x1, s32 y1, s32 x2, s32 y2);
void FUN_0600c484(Obj_0600c2f8 *obj, u16 angle, s32 speed);
void FUN_0600c516(Obj_0600c2f8 *obj);

/* ROM 0x0600C2F8 */
// @func 0x0600C2F8 DECOMPILED
void FUN_0600c2f8(Obj_0600c2f8 *p, s16 idx)
{
    if (p->f3e != idx) {
        p->f44 = CALL_0600AFE0(p->u.v.f30, idx);
        p->f3e = idx;
        p->f34 = 0;
    }
}

/* ROM 0x0600C32A */
// @func 0x0600C32A DECOMPILED
s16 FUN_0600c32a(Obj_0600c2f8 *obj)
{
    return FUN_0600c338(G_060A481C, obj);
}

/* ROM 0x0600C338 */
// @func 0x0600C338 MATCHING
s16 FUN_0600c338(Obj_0600c2f8 *a0, Obj_0600c2f8 *a1)
{
    register Obj_0600c2f8 *p0 = a0;
    register Obj_0600c2f8 *p1 = a1;

    return FUN_0600c34e(p0->pos.x, p0->pos.y, p1->pos.x, p1->pos.y);
}

/* ROM 0x0600C34E */
// @func 0x0600C34E DECOMPILED
s16 FUN_0600c34e(s32 x1, s32 y1, s32 x2, s32 y2)
{
    s16 dx, dy;
    s16 ax, ay;
    s32 ang;

    dx = (s16)((u32)(x1 - x2 + 0x8000) >> 16);
    dy = (s16)((u32)(y1 - y2 + 0x8000) >> 16);

    if (dx == 0 && dy == 0)
        return 0;

    if (dx < 0)
        ax = -dx;
    else
        ax = dx;

    if (dy < 0)
        ay = -dy;
    else
        ay = dy;

    if (ax <= ay) {
        ang = ((s32)ax << 13) / ay;
    } else {
        ang = 0x4000 - (((s32)ay << 13) / ax);
    }

    if (dx < 0)
        ang = -ang;
    if (dy > 0)
        ang = 0x8000 - ang;

    return (s16)ang;
}

/* ROM 0x0600C3E2 */
// @func 0x0600C3E2 DECOMPILED
s16 FUN_0600c3e2(s32 dx_fp, s32 dy_fp)
{
    register s16 dx;
    register s16 dy;
    register s16 ax, ay;
    s32 ang;

    dx = (s16)((u32)(dx_fp + 0x8000) >> 16);
    dy = (s16)((u32)(dy_fp + 0x8000) >> 16);

    if (dx == 0 && dy == 0)
        return 0;

    ax = (dx < 0) ? -dx : dx;
    ay = (dy < 0) ? -dy : dy;

    if (ax <= ay) {
        ang = ((s32)ax << 13) / ay;
    } else {
        ang = 0x4000 - (((s32)ay << 13) / ax);
    }

    if (dx < 0)
        ang = -ang;
    if (dy > 0)
        ang = 0x8000 - ang;

    return (s16)ang;
}

/* ROM 0x0600C484 */
// @func 0x0600C484 DECOMPILED
void FUN_0600c484(Obj_0600c2f8 *obj, u16 angle, s32 speed)
{
    obj->u.v.vx = CALL_060B1B94(TAB_06056AF0[angle >> 6], speed);
    obj->u.v.vy = CALL_060B1B94(-TAB_06056AF0[(u16)(0x4000 - angle) >> 6], speed);
}

/* ROM 0x0600C4D8 */
// @func 0x0600C4D8 MATCHING
void FUN_0600c4d8(Obj_0600c2f8 *obj, u16 angle, s16 speed)
{
    Vec3_0600c2f8 save;

    save = obj->u.vel;
    FUN_0600c484(obj, angle, (s32)speed << 16);
    FUN_0600c516(obj);
    obj->u.vel = save;
}

/* ROM 0x0600C516 */
// @func 0x0600C516 DECOMPILED
void FUN_0600c516(Obj_0600c2f8 *obj)
{
    Vec3_0600c2f8 save;

    save = obj->pos;
    CALL_0600B3E0(obj->f14);
    CALL_0600C560(obj);
    obj->pos = save;
}
