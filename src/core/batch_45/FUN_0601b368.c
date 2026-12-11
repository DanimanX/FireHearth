/* ROM 0x0601B368 */
// @func 0x0601B368 DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad00[92];
    s16 state;
    u8 pad5E[54];
    s8 type;
} Target0601B368;

typedef struct {
    u8 pad00[16];
    s8 state;
    u8 pad11[3];
    s32 unk14;
    s8 dir;
    u8 pad19[3];
    s32 unk1C;
    s32 unk20;
    s32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 ax;
    s32 ay;
    s32 az;
    u8 pad40[48];
    Target0601B368 *target;
    u8 pad74[134];
    s8 unkFA;
} Obj0601B368;

extern void FUN_0600b432(s32 *);
extern s32 FUN_0600c338(Obj0601B368 *, Target0601B368 *);
extern void FUN_0600c484(Obj0601B368 *, s32, s32);
extern s32 FUN_060b1b94(s32, s32);
extern s32 mkr_opposite_dir(s32);
extern void FUN_0600b3ec(s32 *);
extern s32 FUN_06017a20(u32);
extern s32 FUN_0601c4ba(Obj0601B368 *, u32, s32);

s32 FUN_0601b368(Obj0601B368 *obj)
{
    Target0601B368 *target;
    s32 speed;
    s32 fric;
    s32 ang;
    s8 dir;

    switch (obj->state) {
    case 0:
        return 0;

    case 1:
        target = obj->target;
        if (target->state == 0x0200 || target->state == 0x0400) {
            switch (target->type) {
            case 2:
                speed = 0x00048000;
                break;
            case 5:
                if (obj->vx > obj->vy) {
                    speed = obj->vx;
                } else {
                    speed = obj->vy;
                }
                break;
            case 1:
            default:
                speed = 0x00030000;
                break;
            }

            FUN_0600b432(&obj->vx);
            FUN_0600b432(&obj->ax);
            ang = FUN_0600c338(obj, target);
            FUN_0600c484(obj, ang, speed);

            obj->vz = 0x00040000;
            obj->az = -0x00008000;
            obj->ax = -FUN_060b1b94(((const s32 *)0x06056AF0)[((u16)ang) >> 6], 0x2666);
            obj->ay = -FUN_060b1b94(-((const s32 *)0x06056AF0)[((u16)(0x4000 - ang)) >> 6], 0x2666);
            obj->state++;
            return 1;
        }

        if (*(volatile s32 *)0x060A4928 == 0 && *(volatile s8 *)0x0609AC3C == 0) {
            obj->state = 0;
            return 0;
        }

        if (*(volatile s8 *)0x0609AC3C == 0) {
            speed = 0x00030000;
            fric = 0x2666;
        } else {
            speed = 0;
            fric = 0;
        }

        FUN_0600b432(&obj->vx);
        FUN_0600b432(&obj->ax);
        dir = (s8)mkr_opposite_dir(obj->dir);
        ang = ((const s16 *)0x06058150)[dir];
        FUN_0600c484(obj, ang, speed);

        obj->vz = 0x00040000;
        obj->az = -0x00008000;
        obj->ax = -FUN_060b1b94(((const s32 *)0x06056AF0)[((u16)ang) >> 6], fric);
        obj->ay = -FUN_060b1b94(-((const s32 *)0x06056AF0)[((u16)(0x4000 - ang)) >> 6], fric);
        obj->state++;
        return 1;

    case 2:
        FUN_0600b3ec(&obj->unk14);
        if (FUN_06017a20(*(u32 *)((u8 *)0x0609AB34 + (s8)(obj->unkFA * 36))) != 0) {
            *(volatile s8 *)0x0609AB0C = 1;
        } else {
            *(volatile s8 *)0x0609AB0C = 0;
        }

        if (FUN_0601c4ba(obj, 0x0605DC1CU, -1) != 0) {
            obj->vy = 0;
            obj->vx = 0;
            obj->ay = 0;
            obj->ax = 0;
        }

        if (obj->z < 0) {
            obj->z = 0;
            obj->vz = 0;
            obj->az = 0;
        }

        if (((obj->vx < 0 ? -obj->vx : obj->vx) < 0x0CCC ||
             (obj->vy < 0 ? -obj->vy : obj->vy) < 0x0CCC) &&
            obj->z == 0) {
            obj->unk1C += 0x00008000;
            obj->unk20 += 0x00008000;
            obj->state = 0;
            return 0;
        }
        return 1;
    }
}
