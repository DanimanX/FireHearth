/* Translation unit tu_060bd840 (0x060BD840..0x060BD8E4, 164 bytes) */
#include "sh2.h"

extern void FUN_060b2420(void);

#define G_060C47F8 (*(u8 **)0x060C47F8)

#define CALL_060B2420 ((void (*)(void *))(void *)FUN_060b2420)

/* @func 0x060BD840 DECOMPILED */
void FUN_060bd840(void)
{
    s32 i;

    for (i = 0; i < 23; i++) {
        G_060C47F8[i] = 0;
        G_060C47F8[24 + i] = 0;
    }

    ((u32 *)G_060C47F8)[48 / 4] = 0;
    ((u32 *)G_060C47F8)[52 / 4] = (u32)-1;
    ((u32 *)G_060C47F8)[56 / 4] = (u32)-1;
    ((u32 *)G_060C47F8)[60 / 4] = 0;
    ((u32 *)G_060C47F8)[76 / 4] = 0;
    ((u32 *)G_060C47F8)[80 / 4] = 0;
    ((u32 *)G_060C47F8)[84 / 4] = 0;
    ((u32 *)G_060C47F8)[88 / 4] = 0;

    ((u32 *)G_060C47F8)[0x304 / 4] = 0;
    ((u32 *)G_060C47F8)[0x30C / 4] = 0;
    ((u32 *)G_060C47F8)[0x328 / 4] = 0;
    ((u32 *)G_060C47F8)[0x338 / 4] = 0;
    ((u32 *)G_060C47F8)[0x348 / 4] = 0;
    ((u32 *)G_060C47F8)[0x360 / 4] = 0;
    ((u32 *)G_060C47F8)[0x1DC / 4] = 0;
    ((u32 *)G_060C47F8)[0x1E0 / 4] = 0;
}

/* @func 0x060BD8BA DECOMPILED */
void FUN_060bd8ba(void)
{
    u8 buf[12];

    CALL_060B2420(buf);
    G_060C47F8[0x40] = buf[0];
}
