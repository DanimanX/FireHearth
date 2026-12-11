/* Translation unit tu_060bd840 (0x060BD840..0x060BD8E4, 164 bytes) */
#include "sh2.h"

#define G_060C47F8 (*(u8 **)0x060C47F8)

#define CALL_060B2420 ((void (*)(void *))0x060B2420)

/* @func 0x060BD840 DECOMPILED */
void FUN_060bd840(void)
{
    u32 i;

    for (i = 0; i < 23; i++) {
        G_060C47F8[i] = 0;
        G_060C47F8[24 + i] = 0;
    }

    *(u32 *)(G_060C47F8 + 48) = 0;
    *(u32 *)(G_060C47F8 + 52) = (u32)-1;
    *(u32 *)(G_060C47F8 + 56) = (u32)-1;
    *(u32 *)(G_060C47F8 + 60) = 0;
    *(u32 *)(G_060C47F8 + 76) = 0;
    *(u32 *)(G_060C47F8 + 80) = 0;
    *(u32 *)(G_060C47F8 + 84) = 0;
    *(u32 *)(G_060C47F8 + 88) = 0;

    *(u32 *)(G_060C47F8 + 0x304) = 0;
    *(u32 *)(G_060C47F8 + 0x30C) = 0;
    *(u32 *)(G_060C47F8 + 0x328) = 0;
    *(u32 *)(G_060C47F8 + 0x338) = 0;
    *(u32 *)(G_060C47F8 + 0x348) = 0;
    *(u32 *)(G_060C47F8 + 0x360) = 0;
    *(u32 *)(G_060C47F8 + 0x1DC) = 0;
    *(u32 *)(G_060C47F8 + 0x1E0) = 0;
}

/* @func 0x060BD8BA DECOMPILED */
void FUN_060bd8ba(void)
{
    u8 buf[12];

    CALL_060B2420(buf);
    G_060C47F8[0x40] = buf[0];
}
