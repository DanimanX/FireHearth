/* Translation unit tu_060119f4 (0x060119F4..0x0601269C, 3240 bytes) */
#include "sh2.h"

extern void FUN_0601959e(s16 index);
extern void FUN_0600f9f4(s32 a, s32 b);
extern void FUN_0600fcd0(s32 value);
extern s32 mkr_rand_next(void);
extern u8 *FUN_06007f5c(u32 arg);

/* @func 0x060119F4 DECOMPILED */
void FUN_060119f4(void)
{
    s16 i;

    for (i = 0; i < 3; i++)
        FUN_0601959e(i);

    FUN_0600f9f4(1, 3);
    FUN_0600fcd0(57);
}

/* @func 0x06011A30 DECOMPILED */
void FUN_06011a30(u32 arg)
{
    s8 *idx_ptr;
    u32 *table;
    u8 *entry;
    s8 idx;
    u32 x;
    u32 y;
    s32 i;
    s32 angle;
    u8 *obj;

    idx_ptr = (s8 *)0x0609ABDC;
    table = (u32 *)0x0609AB9C;
    entry = (u8 *)table[(s32)(*idx_ptr)];

    if (entry != 0) {
        x = *(u32 *)(entry + 28);
        idx = *idx_ptr;
        *idx_ptr = (s8)(idx + 1);
        entry = (u8 *)table[(s32)idx];
        y = *(u32 *)(entry + 32);
    } else {
        x = *(u32 *)0x060A1458 + (u32)((s32)((double)((mkr_rand_next() % 304) + 8) * 65536.0));
        y = *(u32 *)0x060A145C + (u32)((s32)((double)((mkr_rand_next() % 208) + 8) * 65536.0));
    }

    angle = 0;
    for (i = 0; i < 8; i++) {
        obj = FUN_06007f5c(arg);
        *(u32 *)obj = 0x060115F0;
        *(s16 *)(obj + 238) = -1;
        *(u32 *)(obj + 208) = x;
        *(u32 *)(obj + 212) = y;
        *(s16 *)(obj + 240) = (s16)angle;
        angle += 8191;
    }
}
