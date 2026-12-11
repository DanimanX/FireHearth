/* Translation unit tu_0600a488 (0x0600A488..0x0600A6EC) */
#include "sh2.h"

extern u8 *FUN_06005308(void *handler, s32 priority);
extern void FUN_06055f78(void *dst, const void *src, s32 len);
extern u8 *FUN_060097d8(s32 id);
extern void FUN_0600b07c(u8 *sub, s32 a1, s32 a2, s32 a3, s32 a4);
extern void FUN_0600b424(u8 *dst, u8 *src);
extern void FUN_0600cdc4(s16 *out_a, s16 *out_b, s16 *out_c, s16 *out_d, u8 *obj);
extern u32 FUN_06056308(void);

/* @func 0x0600A488 DECOMPILED */
u8 *FUN_0600a488(u8 *src_obj, s32 dx, s32 dy, s32 scale)
{
    u8 *obj;
    u8 *res;
    u8 b;
    s16 local_0;
    s16 local_4;
    s16 local_8;
    s16 local_12;

    obj = FUN_06005308((void *)0x0600A40Au, 2);
    FUN_06055f78(obj + 20, src_obj + 20, 284);

    *(u8  *)(obj + 12) = 0;
    *(u8  *)(obj + 14) = 0;
    *(u8  *)(obj + 13) = 0;
    *(u8  *)(obj + 17) = 0;
    *(u8  *)(obj + 16) = 0;
    *(u16 *)(obj + 18) = 0;

    res = FUN_060097d8(7);
    *(u16 *)(obj + 20) = *(u16 *)(res + 0);
    *(u32 *)(obj + 68) = *(u32 *)(res + 8);
    *(u32 *)(obj + 64) = 0;
    *(s16 *)(obj + 82) = -3;
    *(u16 *)(obj + 132) = *(u16 *)(res + 12);

    b = *(u8 *)(res + 16);
    *(u8 *)(obj + 135) = b;
    *(u8 *)(obj + 134) = b;
    *(u32 *)(obj + 192) = (u32)res;

    FUN_0600b07c(obj + 20, 8, 0, 0, 0);

    *(u16 *)(obj + 128) = 12;
    FUN_0600b424(obj + 28, src_obj + 28);
    FUN_0600cdc4(&local_8, &local_0, &local_12, &local_4, obj);

    *(s32 *)(obj + 32) = ((s32)local_0 + (s32)local_4) << 15;
    *(s32 *)(obj + 28) += dx;
    *(s32 *)(obj + 32) += dy;
    *(u8  *)(obj + 153) = 1;

    if (scale > 0 && scale != 0x00010000) {
        *(u16 *)(obj + 128) |= 64u;
        *(s32 *)(obj + 180) = scale;
        *(s32 *)(obj + 176) = scale;
    }

    return obj;
}

/* @func 0x0600A590 DECOMPILED */
s32 FUN_0600a590(const u8 *obj)
{
    s16 ranges[6][2];
    s8 key;
    const s16 *weights;
    s16 acc;
    s16 roll;
    s32 i;
    s32 ret;

    key = (s8)obj[0x95];
    if (key == 0) {
        return -1;
    }

    weights = (const s16 *)(0x06057E64UL + (u8)(key * 12));
    acc = 0;
    for (i = 0; i < 6; i++) {
        if (weights[i] > 0) {
            ranges[i][0] = acc;
            ranges[i][1] = acc + weights[i];
            acc = ranges[i][1];
        } else {
            ranges[i][0] = 0;
            ranges[i][1] = 0;
        }
    }

    roll = (s16)(FUN_06056308() & 0x00FF);
    ret = -1;
    for (i = 0; i < 6; i++) {
        if (roll >= ranges[i][0] && roll < ranges[i][1]) {
            ret = i;
            break;
        }
    }

    return ret;
}
