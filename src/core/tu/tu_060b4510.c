/* Translation unit tu_060b4510 (0x060B4510..0x060B45B8) */
#include "sh2.h"

extern void FUN_060b7c68(u32 id);
extern u32  FUN_060b8184(u8 *obj);
extern void FUN_060b8976(u32 a0, u32 a1);

typedef s32 (*Method)(u8 *obj, u32 v);

/* @func 0x060B4510 DECOMPILED */
s32 FUN_060b4510(u8 *obj)
{
    s32 acc;
    u32 hi;
    s32 dividend;

    if (obj == 0) {
        FUN_060b7c68(0x0504);
        return 0;
    }

    acc = ((Method *)*(u32 *)obj)[0x174 / 4](obj, 0x0800u);
    if (acc <= 0)
        return acc;

    hi = *(u32 *)(FUN_060b8184(obj) + 4);
    dividend = (s32)(hi >> 4) - 0x800;
    return acc + ((Method *)*(u32 *)obj)[0x174 / 4](
        obj, (u32)((dividend + 0x7FF) / 0x800) << 11);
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
