/* ROM 0x0601B368 */
// @func 0x0601B368 DECOMPILED
#include "sh2.h"

extern void FUN_0600b432(u8 *);
extern s32 FUN_0600c338(u8 *, u8 *);
extern void FUN_0600c484(u8 *, s32, s32);
extern s32 FUN_060b1b94(s32, s32);
extern s32 mkr_opposite_dir(s32);
extern void FUN_0600b3ec(u8 *);
extern s32 FUN_06017a20(u32);
extern s32 FUN_0601c4ba(u8 *, u32, s32);

s32 FUN_0601b368(u8 *obj)
{
    const s32 *sin_tbl;
    u8 *target;
    s16 state;
    s32 speed;
    s32 fric;
    s32 ang;
    s8 dir;
    s8 idx;
    s8 off;
    s32 vx;
    s32 vy;
    s32 abs_vx;
    s32 abs_vy;

    sin_tbl = (const s32 *)0x06056AF0;

    switch (*(s8 *)(obj + 16)) {
    case 0:
        return 0;

    case 1:
        target = *(u8 **)(obj + 112);
        state = *(s16 *)(target + 92);
        if (state == 0x0200 || state == 0x0400) {
            switch (*(s8 *)(target + 0x94)) {
            case 2:
                speed = 0x00048000;
                break;
            case 5:
                if (*(s32 *)(obj + 40) > *(s32 *)(obj + 44)) {
                    speed = *(s32 *)(obj + 40);
                } else {
                    speed = *(s32 *)(obj + 44);
                }
                break;
            case 1:
            default:
                speed = 0x00030000;
                break;
            }

            FUN_0600b432(obj + 40);
            FUN_0600b432(obj + 52);
            ang = FUN_0600c338(obj, target);
            FUN_0600c484(obj, ang, speed);

            *(s32 *)(obj + 48) = 0x00040000;
            *(s32 *)(obj + 60) = -0x00008000;
            *(s32 *)(obj + 52) = -FUN_060b1b94(sin_tbl[((u16)ang) >> 6], 0x2666);
            *(s32 *)(obj + 56) = -FUN_060b1b94(-sin_tbl[((u16)(0x4000 - ang)) >> 6], 0x2666);
            (*(s8 *)(obj + 16))++;
            return 1;
        }

        if (*(volatile s32 *)0x060A4928 == 0 && *(volatile s8 *)0x0609AC3C == 0) {
            *(s8 *)(obj + 16) = 0;
            return 0;
        }

        if (*(volatile s8 *)0x0609AC3C == 0) {
            speed = 0x00030000;
            fric = 0x2666;
        } else {
            speed = 0;
            fric = 0;
        }

        FUN_0600b432(obj + 40);
        FUN_0600b432(obj + 52);
        dir = (s8)mkr_opposite_dir(*(s8 *)(obj + 24));
        ang = ((const s16 *)0x06058150)[dir];
        FUN_0600c484(obj, ang, speed);

        *(s32 *)(obj + 48) = 0x00040000;
        *(s32 *)(obj + 60) = -0x00008000;
        *(s32 *)(obj + 52) = -FUN_060b1b94(sin_tbl[((u16)ang) >> 6], fric);
        *(s32 *)(obj + 56) = -FUN_060b1b94(-sin_tbl[((u16)(0x4000 - ang)) >> 6], fric);
        (*(s8 *)(obj + 16))++;
        return 1;

    case 2:
        FUN_0600b3ec(obj + 20);
        idx = *(s8 *)(obj + 0xFA);
        off = (s8)((((s32)idx << 3) + (s32)idx) << 2);
        if (FUN_06017a20(*(u32 *)((u8 *)0x0609AB34 + off)) != 0) {
            *(volatile s8 *)0x0609AB0C = 1;
        } else {
            *(volatile s8 *)0x0609AB0C = 0;
        }

        if (FUN_0601c4ba(obj, 0x0605DC1CU, -1) != 0) {
            *(s32 *)(obj + 44) = 0;
            *(s32 *)(obj + 40) = 0;
            *(s32 *)(obj + 56) = 0;
            *(s32 *)(obj + 52) = 0;
        }

        if (*(s32 *)(obj + 36) < 0) {
            *(s32 *)(obj + 36) = 0;
            *(s32 *)(obj + 48) = 0;
            *(s32 *)(obj + 60) = 0;
        }

        vx = *(s32 *)(obj + 40);
        abs_vx = (vx < 0) ? -vx : vx;
        vy = *(s32 *)(obj + 44);
        abs_vy = (vy < 0) ? -vy : vy;

        if ((abs_vx < 0x0CCC || abs_vy < 0x0CCC) && *(s32 *)(obj + 36) == 0) {
            *(s32 *)(obj + 28) += 0x00008000;
            *(s32 *)(obj + 32) += 0x00008000;
            *(s8 *)(obj + 16) = 0;
            return 0;
        }
        return 1;

    default:
        return 0;
    }
}
