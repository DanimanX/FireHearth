/* Translation unit tu_060b2284 (0x060B2284..0x060B2350) */
#include "sh2.h"

extern void FUN_060b7a48(u8 *p);
extern u32  FUN_060b7a5a(u32 a, u8 *b, u8 *c);
extern u32  FUN_060b7878(u32 a, u32 b);

/* @func 0x060B2284 DECOMPILED */
u32 FUN_060b2284(volatile u32 *out1, u32 *out2, u32 *out3)
{
    u8 rec[8];
    u8 msg[8];
    u32 ret;

    FUN_060b7a48(msg);
    msg[0] = 114;

    ret = FUN_060b7a5a(0, msg, rec);

    *out2 = *(u16 *)(rec + 2);
    *out3 = (u32)rec[4];
    *out1 = *(u32 *)(rec + 4);
    *out1 &= 0x00FFFFFFu;

    return ret;
}

/* @func 0x060B22E6 DECOMPILED */
u32 FUN_060b22e6(u32 a, u32 b)
{
    u8 rec[8];
    u8 msg[8];
    u32 v;
    u32 r;

    (void)&a;
    (void)&b;

    FUN_060b7a48(msg);
    msg[0] = 115;
    *(u32 *)(msg + 4) = a;
    msg[4] = 0;

    r = FUN_060b7a5a(0, msg, rec);
    if (r != 0)
        return r;

    v = *(u32 *)rec & 0x00FFFFFFu;
    return FUN_060b7878(v, b);
}
