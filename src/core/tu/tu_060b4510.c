/* Translation unit tu_060b4510 (0x060B4510..0x060B45B8) */
#include "sh2.h"

extern void FUN_060b7c68(u32 id);
extern u32  FUN_060b8184(u8 *obj);
extern s32  FUN_06055958(s32 divisor, s32 dividend);
extern void FUN_060b8976(u32 a0, u32 a1);

typedef s32 (*Method)(u8 *obj, u32 v);

/* @func 0x060B4510 DECOMPILED */
s32 FUN_060b4510(u8 *obj)
{
    u32 base;
    s32 acc;
    u32 hi;
    s32 dividend;
    s32 q;

    if (obj == 0) {
        FUN_060b7c68(0x0504);
        return 0;
    }

    base = *(vu32 *)obj;
    acc = (*(Method *)(base + 0x174))(obj, 0x0800u);
    if (acc <= 0)
        return acc;

    hi = *(vu32 *)(FUN_060b8184(obj) + 4);
    hi = hi >> 2;
    hi = hi >> 2;
    dividend = (s32)hi - 0x800;
    q = FUN_06055958(0x0800, (s32)(0x7FFu + (u32)dividend));
    base = *(vu32 *)obj;
    return acc + (*(Method *)(base + 0x174))(obj, (u32)q << 11);
}

/* @func 0x060B4580 DECOMPILED */
void FUN_060b4580(u32 a0, u32 a1)
{
    if (a0 == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    FUN_060b8976(a0, a1);
}
