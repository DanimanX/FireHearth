/* Translation unit tu_060b5350 (0x060B5350..0x060B540C, 188 bytes) */
#include "sh2.h"

#define G_060C46C8 (*(u8 **)0x060C46C8)

/* @func 0x060B5350 DECOMPILED */
void FUN_060b5350(void)
{
    volatile u32 *table = (volatile u32 *)(G_060C46C8 + 4);

    table[0] = 0x060BB5CA;
    table[1] = 0x060BB6FC;
    table[2] = 0x060BB7E2;
    table[3] = 0x060BB7D6;
}

/* @func 0x060B5368 DECOMPILED */
void FUN_060b5368(s32 input_value)
{
    s32 i;
    u32 *ptr;

    *(u32 *)G_060C46C8 = (u32)input_value;
    FUN_060b5350();

    *(u32 *)(G_060C46C8 + 0x94) = 0;
    *(u32 *)(G_060C46C8 + 0xB4) = 0;
    *(u32 *)(G_060C46C8 + 0xA8) = 0;
    *(u32 *)(G_060C46C8 + 0xB0) = 0;
    *(u32 *)(G_060C46C8 + 0xAC) = 0;
    *(u32 *)(G_060C46C8 + 0xB8) = 0;
    *(u32 *)(G_060C46C8 + 0xC4) = 0;

    ptr = (u32 *)(G_060C46C8 + 0xC60);
    for (i = 0; i < input_value; i++) {
        *ptr = 0;
        ptr = (u32 *)((u8 *)ptr + 0xA8);
    }

    ptr = (u32 *)(G_060C46C8 + 0x438);
    ptr[0] = 0;
    ptr[3] = 0;
    ptr[2] = 0;
    ptr[1] = 0;
    ptr[4] = 0;

    ptr = (u32 *)(G_060C46C8 + 0x44C);
    ptr[0] = 0;
    ptr[3] = 0;
    ptr[2] = 0;
    ptr[1] = 0;
    ptr[4] = 0;
}
