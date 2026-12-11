/* Translation unit tu_0600cdc4 (0x0600CDC4..0x0600D01C, 600 bytes)
 *
 * Sprite bounding-box computation, directional angle quantization helpers,
 * and velocity-from-direction wrapper.
 */
#include "sh2.h"

extern void FUN_0600ad84(void);
extern void FUN_0600ada4(void);
extern void FUN_0600c34e(void);
extern void FUN_0600d01c(void);

typedef struct {
    s16 ox;
    s16 oy;
    s16 flags_idx;
    s16 pad06;
} SprPart_0600cdc4;

typedef struct {
    u8  pad00[12];
    s16 base_idx;
} SprInfo_0600cdc4;

typedef struct {
    u8                pad00[4];
    s8                dir;       /* +0x04 (+24 in Obj) */
    u8                pad05[3];
    s32               x;         /* +0x08 (+28 in Obj) */
    s32               y;         /* +0x0C (+32 in Obj) */
    u8                pad10[4];
    s32               vx;        /* +0x14 (+40 in Obj) */
    s32               vy;        /* +0x18 (+44 in Obj) */
    u8                pad1c[40];
    SprPart_0600cdc4 *parts;     /* +0x44 (+88 in Obj) */
    u8                pad48[100];
    SprInfo_0600cdc4 *info;      /* +0xAC (+192 in Obj) */
} ObjBody_0600cdc4;

typedef struct {
    u8               pad00[20];
    ObjBody_0600cdc4 body;
} Obj_0600cdc4;

#define G_060A481C (*(Obj_0600cdc4 *volatile *)0x060A481C)
#define DIR_TAB_06058160 ((const s8 *)0x06058160)

#define CALL_0600AD84 ((s16 (*)(s16))(void *)FUN_0600ad84)
#define CALL_0600ADA4 ((s16 (*)(s16))(void *)FUN_0600ada4)
#define CALL_0600C34E ((s16 (*)(s32, s32, s32, s32))(void *)FUN_0600c34e)
#define CALL_0600D01C ((void (*)(s32 *, s32 *, s8, s8, s8))(void *)FUN_0600d01c)

static s32 helper_0600ceac(Obj_0600cdc4 *a0, Obj_0600cdc4 *a1, s32 mode);
s32 FUN_0600ced2(s32 a0, s32 a1, s32 a2, s32 a3, s32 mode);

/* ROM 0x0600CDC4 */
// @func 0x0600CDC4 DECOMPILED
void FUN_0600cdc4(s16 *out_min_x, s16 *out_min_y, s16 *out_max_x, s16 *out_max_y, Obj_0600cdc4 *obj)
{
    register s16 min_x = 0x7FFF;
    register s16 min_y = 0x7FFF;
    register s16 max_x = 0;
    register s16 max_y = 0;
    ObjBody_0600cdc4 *b = &obj->body;
    s16 base_x;
    s16 base_y;
    s16 base_idx;
    register SprPart_0600cdc4 *part;

    base_x = (s16)((u32)b->x >> 16);
    base_y = (s16)((u32)b->y >> 16);
    base_idx = b->info->base_idx;
    part = b->parts;

    for (;;) {
        s16 idx = base_idx + (part->flags_idx & 0x7FFF);
        register s16 x0 = base_x + part->ox;
        s16 x1 = x0 + CALL_0600AD84(idx);
        register s16 y0 = base_y + part->oy;
        s16 y1 = y0 + CALL_0600ADA4(idx);

        if (x0 < min_x)
            min_x = x0;
        if (x1 > max_x)
            max_x = x1;
        if (y0 < min_y)
            min_y = y0;
        if (y1 > max_y)
            max_y = y1;

        if (part->flags_idx < 0)
            break;
        part++;
    }

    *out_min_x = min_x;
    *out_max_x = max_x;
    *out_min_y = min_y;
    *out_max_y = max_y;
}

/* ROM 0x0600CE9A */
// @func 0x0600CE9A DECOMPILED
s32 FUN_0600ce9a(Obj_0600cdc4 *obj, s32 mode)
{
    return helper_0600ceac(G_060A481C, obj, mode);
}

static s32 helper_0600ceac(Obj_0600cdc4 *a0, Obj_0600cdc4 *a1, s32 mode)
{
    register Obj_0600cdc4 *p0 = a0;
    register Obj_0600cdc4 *p1 = a1;

    return FUN_0600ced2(p0->body.x, p0->body.y, p1->body.x, p1->body.y, mode);
}

/* ROM 0x0600CED2 */
// @func 0x0600CED2 DECOMPILED
s32 FUN_0600ced2(s32 a0, s32 a1, s32 a2, s32 a3, s32 mode)
{
    u16 angle;

    angle = (u16)CALL_0600C34E(a0, a1, a2, a3);

    switch (mode) {
    case 1:
        return DIR_TAB_06058160[((s32)((angle + 0x2000) & 0x0000C000)) >> 13];
    case 2:
        return DIR_TAB_06058160[((s32)((angle & 0x0000C000) + 0x2000)) >> 13];
    default:
        return DIR_TAB_06058160[((s32)((angle + 0x1000) & 0x0000E000)) >> 13];
    }
}

/* ROM 0x0600CFD4 */
// @func 0x0600CFD4 DECOMPILED
void FUN_0600cfd4(Obj_0600cdc4 *obj, s32 v, s8 a, s8 b)
{
    s32 vy;
    s32 vx;

    vy = v;
    vx = v;
    CALL_0600D01C(&vx, &vy, obj->body.dir, a, b);
    obj->body.vx = vx;
    obj->body.vy = vy;
}
