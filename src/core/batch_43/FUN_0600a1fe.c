/* ROM 0x0600A1FE */
// @func 0x0600A1FE DECOMPILED
#include "sh2.h"

extern u8 *FUN_060084ce(u8 *obj);
extern s32 FUN_060098c4(u8 *other);
extern void FUN_0600cdc4(s16 *a, s16 *b, s16 *c, s16 *d, u8 *obj);
extern s32 FUN_060b1ba8(s32 a, s32 b);
extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_060088c4(s16 id);
extern void FUN_06008edc(u8 *obj, s32 a, s32 b);
extern void FUN_06009108(u8 *obj, s32 a);
extern void FUN_0600b432(u8 *ptr);

s32 FUN_0600a1fe(u8 *obj)
{
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    s32 res;
    s8 state;
    s16 timer;
    s32 tmp;

    res = FUN_060098c4(FUN_060084ce(obj));
    if (res == 2) {
        state = *(s8 *)(obj + 17);
        if (state == 0) {
            *(u16 *)(obj + 0x80) |= 2;
            *(u16 *)(obj + 0x80) |= 64;
            *(s32 *)(obj + 0xB0) = 0x00010000;
            *(s32 *)(obj + 0xB4) = 0x00010000;
            FUN_0600cdc4(&v2, &v0, &v3, &v1, obj);
            *(s16 *)(obj + 0xAE) = (s16)(((v0 + v1) >> 1) - (s16)(*(u32 *)(obj + 32) >> 16));
            *(s16 *)(obj + 18) = 8;
            *(s8 *)(obj + 17) = (s8)(*(s8 *)(obj + 17) + 1);
            return 1;
        } else if (state == 1) {
            timer = (s16)(*(s16 *)(obj + 18) - 1);
            *(s16 *)(obj + 18) = timer;
            if (timer >= 0) {
                *(s32 *)(obj + 0xB0) = FUN_060b1ba8(*(s32 *)(obj + 0xB0), 0x00018000);
                *(s32 *)(obj + 0xB4) = FUN_060b1b94(*(s32 *)(obj + 0xB4), 0x00018000);
                return 1;
            }
        } else {
            return 1;
        }
    }

    *(s8 *)(obj + 16) = 0;
    *(s8 *)(obj + 17) = 0;
    tmp = FUN_060088c4(*(s16 *)(obj + 20));
    FUN_06008edc(obj, *(s32 *)(obj + 0xBC), tmp);
    FUN_06009108(obj, *(s32 *)(obj + 0xC0));
    FUN_0600b432(obj + 40);
    FUN_0600b432(obj + 52);

    *(s32 *)(obj + 72) = 0;
    *(s16 *)(obj + 78) = 0;
    *(s16 *)(obj + 80) = 0;
    *(s8 *)(obj + 85) = 0;
    *(s16 *)(obj + 82) = 0;
    *(s32 *)(obj + 100) = *(s32 *)(obj + 120);
    *(s32 *)(obj + 104) = *(s32 *)(obj + 124);

    *(u16 *)(obj + 0x80) &= (u16)0xFFFD;
    *(u16 *)(obj + 0x80) &= (u16)0xFFBF;
    *(u16 *)(obj + 0x80) &= (u16)0xFF7F;
    *(u16 *)(obj + 0x82) |= 4;
    *(s16 *)(obj + 18) = 2700;
    return 0;
}
