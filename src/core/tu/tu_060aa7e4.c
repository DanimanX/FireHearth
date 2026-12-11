/* Translation unit tu_060aa7e4 (0x060AA7E4..0x060AA8B4, 208 bytes) */
#include "sh2.h"

#define G_060C0CE8 (*(u8 * volatile *)0x060C0CE8)

/* @func 0x060AA7E4 DECOMPILED */
void FUN_060aa7e4(void)
{
    *(volatile u8 *)0x060C0D0C = 1;
    *(volatile u8 *)0x060C0D0D = 0;
    *(volatile u8 *)0x060C0D0E = 0;
    *(volatile u8 *)0x060C0D0F = 0;
    *(volatile u8 *)0x060C0D10 = 0;
    *(volatile u8 *)0x060C0D11 = 0;
    *(volatile u8 *)0x060C0CC8 = 0;
    *(volatile u32 *)0x060C0CA4 = 0;
    *(volatile u32 *)0x060C0CF8 = 0;
    *(volatile u32 *)0x060C0CFC = 0;
    *(volatile u32 *)0x060C0D04 = 0;
    *(volatile u8 *)0x060C0C96 = 0;

    G_060C0CE8[0] = 0xF0;
    G_060C0CE8[1] = 0;
    G_060C0CE8[2] = 0xF0;
    G_060C0CE8[3] = 0;
}

/* @func 0x060AA840 DECOMPILED */
u32 FUN_060aa840(void)
{
    if ((*(volatile u8 *)0x20100063 & 1) == 1)
        return 1;
    *(volatile u8 *)0x20100063 = 1;
    *(volatile u8 *)0x20100001 = *(volatile u8 *)0x060C0C93;
    *(volatile u8 *)0x20100003 = *(volatile u8 *)0x060C0C94;
    *(volatile u8 *)0x20100005 = *(volatile u8 *)0x060C0C95;
    *(volatile u8 *)0x2010001F = 16;
    return 0;
}
