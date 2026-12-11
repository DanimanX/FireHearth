/* Translation unit tu_060b2200 (0x060B2200..0x060B2284, 132 bytes) */
#include "sh2.h"

extern void FUN_060b7a48(void *dst);
extern void FUN_060b7a5e(u16 code, void *pkt);

/* @func 0x060B2200 DECOMPILED */
void FUN_060b2200(u32 a, u32 b)
{
    u8 buf[8];

    FUN_060b7a48(buf);
    buf[0] = 112;
    *(u32 *)(buf + 4) = b;
    buf[4] = (u8)a;
    FUN_060b7a5e(0x0200, buf);
}

/* @func 0x060B223C DECOMPILED */
void FUN_060b223c(u32 a, u32 b)
{
    u8 buf[8];

    FUN_060b7a48(buf);
    buf[0] = 113;
    *(u32 *)(buf + 4) = b;
    buf[4] = (u8)a;
    FUN_060b7a5e(0x0200, buf);
}
