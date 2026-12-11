/* Translation unit tu_0600a0b4 (0x0600A0B4..0x0600A3AC, 760 bytes) */
#include "sh2.h"

typedef struct Info {
    s16 f00;
    u8 pad02[6];
    u32 f08;
    s16 f0c;
    u8 pad0e[2];
    s8 f10;
} Info;

typedef struct Obj {
    u8 pad00[12];
    s8 f0c;          /* +0x0C (12) */
    s8 f0d;          /* +0x0D (13) */
    s8 f0e;          /* +0x0E (14) */
    u8 pad0f;
    s8 state;        /* +0x10 (16) */
    s8 substate;     /* +0x11 (17) */
    s16 timer;       /* +0x12 (18) */
    s16 id;          /* +0x14 (20) */
    u8 pad16[10];
    s32 y;           /* +0x20 (32) */
    u8 pad24[4];
    u8 f28[12];      /* +0x28 (40) */
    u8 f34[12];      /* +0x34 (52) */
    s32 f40;         /* +0x40 (64) */
    u32 f44;         /* +0x44 (68) */
    s32 f48;         /* +0x48 (72) */
    u8 pad4c[2];
    s16 f4e;         /* +0x4E (78) */
    s16 f50;         /* +0x50 (80) */
    s16 f52;         /* +0x52 (82) */
    u8 pad54;
    s8 f55;          /* +0x55 (85) */
    u8 pad56[14];
    s32 vx;          /* +0x64 (100) */
    s32 vy;          /* +0x68 (104) */
    u8 pad6c[12];
    s32 saved_vx;    /* +0x78 (120) */
    s32 saved_vy;    /* +0x7C (124) */
    u16 flags0;      /* +0x80 (128) */
    u16 flags1;      /* +0x82 (130) */
    s16 f84;         /* +0x84 (132) */
    s8 f86;          /* +0x86 (134) */
    s8 f87;          /* +0x87 (135) */
    u8 pad88[17];
    s8 f99;          /* +0x99 (153) */
    u8 pad9a[20];
    s16 fae;         /* +0xAE (174) */
    s32 fb0;         /* +0xB0 (176) */
    s32 fb4;         /* +0xB4 (180) */
    u8 padb8[4];
    s32 fbc;         /* +0xBC (188) */
    Info *info;      /* +0xC0 (192) */
    u8 padc4[40];
    struct Obj *parent; /* +0xEC (236) */
} Obj;

extern void *FUN_060084ce(Obj *obj);
extern s32 FUN_060098c4(void *other);
extern Obj *FUN_06005308(u32 fn, s32 arg1);
extern void FUN_06055f78(void *dst, void *src, s32 len);
extern Info *FUN_060097d8(s32 idx);
extern void FUN_0600b07c(void *ptr, s32 a, s32 b, s32 c, s32 d);
extern void FUN_0600cdc4(s16 *p2, s16 *p0, s16 *p3, s16 *p1, Obj *ent);
extern s32 FUN_060b1ba8(s32 a, s32 b);
extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_060088c4(s16 id);
extern void FUN_06008edc(Obj *obj, s32 a, s32 b);
extern void FUN_06009108(Obj *obj, Info *a);
extern void FUN_0600b432(void *ptr);

/* @func 0x0600A0B4 DECOMPILED */
s32 FUN_0600a0b4(Obj *obj)
{
    s16 loc0;
    s16 loc1;
    s16 loc2;
    s16 loc3;
    void *val;
    s8 type;
    Obj *ent;
    Info *info;

    val = FUN_060084ce(obj);

    switch (obj->state) {
    case 0:
        type = (s8)FUN_060098c4(val);
        ent = FUN_06005308(((u32 *)0x06057DF0)[type], 2);
        FUN_06055f78(&ent->id, &obj->id, 284);

        ent->f0c = 0;
        ent->f0e = 0;
        ent->f0d = 0;
        ent->substate = 0;
        ent->state = 0;
        ent->timer = 0;

        info = FUN_060097d8(type + 4);
        ent->id = info->f00;
        ent->f44 = info->f08;
        ent->f40 = 0;
        ent->f52 = -3;
        ent->f84 = info->f0c;
        ent->f87 = info->f10;
        ent->f86 = info->f10;
        ent->info = info;

        FUN_0600b07c(&ent->id, 8, 0, 0, 0);
        ent->flags0 = 12;

        FUN_0600cdc4(&loc2, &loc0, &loc3, &loc1, ent);
        ent->y = ((s32)loc0 + (s32)loc1) << 15;
        ent->f99 = 1;
        ent->parent = obj;

        obj->saved_vx = obj->vx;
        obj->saved_vy = obj->vy;
        obj->vx = 0;
        obj->vy = 0;
        obj->state++;
        break;
    case 1:
        if (obj->substate != 0) {
            obj->substate = 0;
            return 0;
        }
        break;
    }

    return 1;
}

/* @func 0x0600A1FE DECOMPILED */
s32 FUN_0600a1fe(Obj *obj)
{
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    s32 tmp;

    switch (FUN_060098c4(FUN_060084ce(obj))) {
    case 0:
    case 1:
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            obj->flags0 |= 2;
            obj->flags0 |= 64;
            obj->fb0 = 0x00010000;
            obj->fb4 = 0x00010000;
            FUN_0600cdc4(&v2, &v0, &v3, &v1, obj);
            obj->fae = (s16)(((v0 + v1) >> 1) - (s16)(obj->y >> 16));
            obj->timer = 8;
            obj->substate++;
            return 1;
        case 1:
            if (--obj->timer >= 0) {
                obj->fb0 = FUN_060b1ba8(obj->fb0, 0x00018000);
                obj->fb4 = FUN_060b1b94(obj->fb4, 0x00018000);
                return 1;
            }
            break;
        default:
            return 1;
        }
        break;
    }

    obj->state = 0;
    obj->substate = 0;
    tmp = FUN_060088c4(obj->id);
    FUN_06008edc(obj, obj->fbc, tmp);
    FUN_06009108(obj, obj->info);
    FUN_0600b432(obj->f28);
    FUN_0600b432(obj->f34);

    obj->f48 = 0;
    obj->f4e = 0;
    obj->f50 = 0;
    obj->f55 = 0;
    obj->f52 = 0;
    obj->vx = obj->saved_vx;
    obj->vy = obj->saved_vy;

    obj->flags0 &= ~2;
    obj->flags0 &= ~64;
    obj->flags0 &= ~128;
    obj->flags1 |= 4;
    obj->timer = 2700;
    return 0;
}
