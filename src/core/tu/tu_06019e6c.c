/* Translation unit tu_06019e6c (0x06019E6C..0x0601A134, 712 bytes) */
#include "sh2.h"

typedef struct {
    u8 pad00[0x0C];
    s8 type;
    s8 subtype;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    u8 pad30[0x04];
    s32 pos_x;
    s32 pos_y;
    u8 pad3C[0xC4];
    s32 spd_x;
    s32 spd_y;
    u8 pad108[0x0C];
    s32 f114;
    u8 pad118[0x02];
    u16 angle;
} Obj_06019e6c;

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s16 FUN_0600d10c(s32 a, s32 b);
extern s32 FUN_060b1ba8(s32 a, s32 b);

#define SIN_TBL ((s32 *)0x06056AF0)
#define ABS_VAL(x) (((x) < 0) ? -(x) : (x))

/* @func 0x06019E6C DECOMPILED */
void FUN_06019e6c(Obj_06019e6c *obj)
{
    s32 spx;
    s32 spy;
    s32 speed;

    if (*(s8 *)0x060A4858 == 0) {
        if (obj->f114 < 32) {
            spx = 0;
            spy = 0;
        } else {
            switch (obj->type) {
            case 3:
                speed = 0x1999;
                break;
            case 4:
            case 5:
            case 6:
            case 8:
                speed = 0;
                break;
            case 16:
                speed = 0x3332;
                break;
            default:
                speed = 0x2666;
                break;
            }
            spx = speed;
            spy = speed;
        }

        obj->pos_x -= FUN_060b1b94(SIN_TBL[(u16)obj->angle >> 6], spx);
        obj->pos_y -= FUN_060b1b94(-SIN_TBL[(u16)(-obj->angle + 0x4000) >> 6], spy);
    }
}

/* @func 0x06019F08 DECOMPILED */
void FUN_06019f08(Obj_06019e6c *obj)
{
    s32 type;
    s32 spx;
    s32 spy;

    type = obj->type;
    switch (type) {
    case 3:
        spx = 0x00030000;
        spy = 0x00030000;
        break;
    case 4:
    case 5:
    case 6:
        if (obj->subtype == 3) {
            spx = 0x00030000;
            spy = 0x00030000;
        } else {
            spx = 0x00020000;
            spy = 0x00020000;
        }
        break;
    case 8:
        spx = 0;
        spy = 0;
        break;
    default:
        spx = 0x00020000;
        spy = 0x00020000;
        break;
    }

    if (*(s8 *)0x0609AB0B != 0 && type != 16) {
        spx = spy = 0x00040000;
    }

    if (FUN_0600d10c(obj->f28, obj->f2C) != 0) {
        spx = FUN_060b1ba8(spx, 0x00016A09);
        spy = FUN_060b1ba8(spy, 0x00016A09);
    }

    obj->spd_x = spx;
    obj->spd_y = spy;
}

/* @func 0x06019FB6 DECOMPILED */
void FUN_06019fb6(Obj_06019e6c *obj)
{
    s32 speed;

    if (obj->f114 < 32) {
        obj->spd_x = ABS_VAL((*(Obj_06019e6c **)0x060A481C)->spd_x);
        obj->spd_y = ABS_VAL((*(Obj_06019e6c **)0x060A481C)->spd_y);
    } else {
        switch (obj->type) {
        case 3:
            speed = 0x00030000;
            break;
        case 4:
        case 5:
        case 6:
            if (obj->subtype == 3) {
                speed = 0x00030000;
            } else {
                speed = 0x00020000;
            }
            break;
        case 8:
            speed = 0;
            break;
        default:
            speed = 0x00020000;
            break;
        }

        if (*(s8 *)0x0609AB0B != 0 && obj->type != 16) {
            speed = 0x00040000;
        }

        obj->spd_x = ABS_VAL(FUN_060b1b94(SIN_TBL[(u16)obj->angle >> 6], speed));
        obj->spd_y = ABS_VAL(FUN_060b1b94(-SIN_TBL[(u16)(-obj->angle + 0x4000) >> 6], speed));
    }
}
