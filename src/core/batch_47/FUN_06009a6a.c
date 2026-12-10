/* ROM 0x06009A6A */
// @func 0x06009A6A DECOMPILED
#include "sh2.h"

#define G_060A481C (*(volatile u8 **)0x060A481Cu)
#define G_060BFC30 (*(volatile s8  *)0x060BFC30u)

extern void FUN_0600b3ec(u8 *sub);
extern void FUN_0600b424(u8 *dst, u8 *src);
extern void FUN_0600b432(u8 *dst);
extern s32 FUN_0600c338(u8 *obj, volatile u8 *target);
extern void FUN_0600c484(u8 *obj, s32 angle, s32 speed);
extern s32 FUN_0600c560(u8 *obj);
extern s32 FUN_060b1b94(s32 a, s32 b);

/* Updates entity knockback/hit-reaction physics state machine. */
s32 FUN_06009a6a(u8 *obj)
{
    const s32 *sin_tbl;
    u8 *attacker;
    s8 kb_type;
    s16 atk_type;
    u16 ang;
    s32 speed;
    s32 vz;
    s32 gz;
    s32 decel;
    s32 vx;
    s32 vy;

    kb_type = *(volatile s8 *)(obj + 0x93);
    if (kb_type == 0) {
        obj[16] = 0u;
        return 0;
    }

    sin_tbl = (const s32 *)0x06056AF0u;

    switch (obj[16]) {
    case 0:
        return 0;

    case 1:
        attacker = *(u8 **)(obj + 112);
        atk_type = *(volatile s16 *)(attacker + 92);
        if (atk_type != 1 && atk_type != 2 && atk_type != 4) {
            return 0;
        }

        if (G_060BFC30 == 2 && atk_type == 4) {
            if (kb_type == 2 || kb_type == 4) {
                FUN_0600b432(obj + 40);
                *(volatile s32 *)(obj + 60) = 0;
                ang = *(const u16 *)(0x06058150u + (u32)attacker[24] * 2u);
                *(volatile s32 *)(obj + 52) = FUN_060b1b94(sin_tbl[ang >> 6], 0x00008000);
                *(volatile s32 *)(obj + 56) = FUN_060b1b94(-sin_tbl[(u16)(0x4000u - ang) >> 6], 0x00008000);
                obj[16] = 3u;
            } else {
                obj[16] = 0u;
            }
            return 0;
        }

        speed = 0;
        vz = 0;
        gz = 0;
        decel = 0;
        switch (kb_type) {
        case 1:
            speed = 0x00030000;
            vz = 0x00040000;
            gz = 0x00008000;
            decel = 0x2666;
            break;
        case 2:
            speed = 0x00048000;
            vz = 0x00040000;
            gz = 0x00008000;
            decel = 0x2666;
            break;
        case 3:
            speed = 0x00030000;
            vz = 0;
            gz = 0;
            decel = 0x2666;
            break;
        case 4:
            speed = 0x00048000;
            vz = 0;
            gz = 0;
            decel = 0x2666;
            break;
        default:
            break;
        }

        *(volatile s32 *)(obj + 0xCC) = *(volatile s32 *)(obj + 36);
        FUN_0600b424(obj + 0xD0, obj + 40);
        FUN_0600b424(obj + 0xDC, obj + 52);
        FUN_0600b432(obj + 40);
        FUN_0600b432(obj + 52);

        ang = (u16)FUN_0600c338(obj, G_060A481C);
        FUN_0600c484(obj, (s32)ang, speed);
        *(volatile s32 *)(obj + 48) = vz;
        *(volatile s32 *)(obj + 60) = -gz;
        *(volatile s32 *)(obj + 52) = -FUN_060b1b94(sin_tbl[ang >> 6], decel);
        *(volatile s32 *)(obj + 56) = -FUN_060b1b94(-sin_tbl[(u16)(0x4000u - ang) >> 6], decel);

        obj[16] = (u8)(obj[16] + 1u);
        return 0;

    case 2:
        FUN_0600b3ec(obj + 20);
        if (FUN_0600c560(obj) != 0) {
            *(volatile s32 *)(obj + 44) = 0;
            *(volatile s32 *)(obj + 40) = 0;
            *(volatile s32 *)(obj + 56) = 0;
            *(volatile s32 *)(obj + 52) = 0;
        }

        if (*(volatile s32 *)(obj + 36) < *(volatile s32 *)(obj + 0xCC)) {
            *(volatile s32 *)(obj + 36) = *(volatile s32 *)(obj + 0xCC);
            *(volatile s32 *)(obj + 48) = 0;
            *(volatile s32 *)(obj + 60) = 0;
        }

        vx = *(volatile s32 *)(obj + 40);
        if (vx < 0) {
            vx = -vx;
        }
        vy = *(volatile s32 *)(obj + 44);
        if (vy < 0) {
            vy = -vy;
        }

        if (vx < 0x0CCC && vy < 0x0CCC && *(volatile s32 *)(obj + 36) == *(volatile s32 *)(obj + 0xCC)) {
            FUN_0600b424(obj + 40, obj + 0xD0);
            FUN_0600b424(obj + 52, obj + 0xDC);
            obj[16] = 0u;
            return 0;
        }
        return 1;

    case 3:
        *(volatile s32 *)(obj + 40) += *(volatile s32 *)(obj + 52);
        *(volatile s32 *)(obj + 44) += *(volatile s32 *)(obj + 56);
        *(volatile s32 *)(obj + 28) += *(volatile s32 *)(obj + 40);
        *(volatile s32 *)(obj + 32) += *(volatile s32 *)(obj + 44);

        if ((*(volatile u16 *)(obj + 0x82) & 2u) != 0u) {
            return 1;
        }

        FUN_0600b432(obj + 40);
        FUN_0600b432(obj + 52);
        obj[16] = 0u;
        obj[0x89] = (u8)0xFFu;
        return 0;

    default:
        return 0;
    }
}
