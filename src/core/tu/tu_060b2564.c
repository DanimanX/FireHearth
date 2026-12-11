/* Translation unit tu_060b2564 (0x060B2564..0x060B2610, 172 bytes) */
#include "sh2.h"

extern void FUN_060b7a48(void *pkt);
extern s32  FUN_060b7a5a(u32 a, void *pkt, void *out);
extern s32  FUN_060b7878(u32 n, u32 dst);

/* @func 0x060B2564 DECOMPILED */
s32 FUN_060b2564(u32 a)
{
    struct { u8 b[8]; } pkt;
    struct { u32 f0; u32 f1; } resp;
    s32 r;

    FUN_060b7a48(&pkt);
    pkt.b[0] = 2;

    r = FUN_060b7a5a(0, &pkt, &resp);
    if (r != 0)
        return r;

    return FUN_060b7878(resp.f0 & 0x00FFFFFFu, a);
}

/* @func 0x060B25BC DECOMPILED */
u32 FUN_060b25bc(u32 a, u32 *out)
{
    struct { u8 b[8]; } pkt;
    struct { u32 f0; u32 f1; } area;
    u32 r;

    FUN_060b7a48(&pkt);
    pkt.b[0] = 3;
    pkt.b[1] = (u8)a;

    r = (u32)FUN_060b7a5a(0, &pkt, &area);
    *out = area.f1;
    return r;
}
