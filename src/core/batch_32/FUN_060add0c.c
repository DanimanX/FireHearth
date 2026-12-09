/* ROM 0x060ADD0C */
// @func 0x060ADD0C DECOMPILED
#include "sh2.h"

extern void FUN_060563cc(u32 channel, u32 value, u32 base);

#define G_060ADD74 (*(u16 *)0x060ADD74)
#define G_060ADD76 (*(u16 *)0x060ADD76)
#define G_060ADDE8 (*(u16 *)0x060ADDE8)

void FUN_060add0c(u32 condition)
{
    u32 *work_ram_base;
    u32 mask;
    u32 channel;
    u32 result;
    s16 delta0;
    s16 delta1;
    s16 delta2;
    s16 delta3;
    s16 delta4;
    s16 delta5;

    work_ram_base = (u32 *)0x060C3568;
    mask = G_060ADD76;
    channel = 1;

    if (condition) {
        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta0 = *(s16 *)(work_ram_base + 4);
        result = (*(u16 *)(work_ram_base + 4) & mask) + (u32)delta0;
        *(u16 *)(work_ram_base + 4) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta1 = *(s16 *)(work_ram_base + 6);
        result = (*(u16 *)(work_ram_base + 6) & mask) + (u32)delta1;
        *(u16 *)(work_ram_base + 6) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta2 = *(s16 *)(work_ram_base + 8);
        result = (*(u16 *)(work_ram_base + 8) & mask) + (u32)delta2;
        *(u16 *)(work_ram_base + 8) = (u16)result;
    } else {
        channel = 1;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta3 = *(s16 *)(work_ram_base + 10);
        result = (*(u16 *)(work_ram_base + 10) & mask) + (u32)delta3;
        *(u16 *)(work_ram_base + 10) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta4 = *(s16 *)(work_ram_base + 12);
        result = (*(u16 *)(work_ram_base + 12) & mask) + (u32)delta4;
        *(u16 *)(work_ram_base + 12) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta5 = *(s16 *)(work_ram_base + 14);
        result = (*(u16 *)(work_ram_base + 14) & mask) + (u32)delta5;
        *(u16 *)(work_ram_base + 14) = (u16)result;
    }
}
