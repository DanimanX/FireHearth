/* ROM 0x060AF2B8 */
// @func 0x060AF2B8 DECOMPILED
#include "sh2.h"

#define G_060C3BCC (*(u16 *)0x060C3BCC)
#define G_25D00000 (*(u16 *)0x25D00000)
#define G_060C5528 (*(u32 *)0x060C5528)
#define G_060C3BC4 (*(u32 *)0x060C3BC4)
#define G_060C3BC8 (*(u32 *)0x060C3BC8)
#define G_060C5526 (*(u16 *)0x060C5526)
#define G_060C3BD0 (*(u16 *)0x060C3BD0)
#define G_060C3BD2 (*(u16 *)0x060C3BD2)

void FUN_060af2b8(u32 arg0, u32 arg1)
{
    u16 masked_arg0;
    u16 zero_val;
    u32 table_entry;
    u32 table_base;
    u32 saved_arg0;
    u32 saved_arg1;

    masked_arg0 = arg0 & 7;
    G_060C3BCC = masked_arg0;
    G_25D00000 = masked_arg0;

    if (masked_arg0 > 7) {
        zero_val = 0;
    } else {
        zero_val = masked_arg0;
    }

    table_base = G_060C5528;
    table_entry = table_base + (zero_val << 2);
    G_060C3BC4 = table_entry;

    saved_arg0 = table_entry;
    G_060C3BC8 = *(u32 *)((u32)&(*(u16 *)table_entry) + 2);

    saved_arg1 = arg1 & 0xFFFF;
    if (saved_arg1 == 1) {
        G_060C3BC8 = G_060C3BC8 << 1;
    }

    if ((arg0 & 0xFFFF) == 1 || (arg0 & 0xFFFF) == 3) {
        G_060C5526 = 1;
    } else {
        G_060C5526 = zero_val;
    }

    if ((arg1 & 0xFFFF) == 0) {
        G_060C3BD0 = 8;
    } else {
        G_060C3BD0 = zero_val;
    }

    G_060C3BD2 = zero_val;
}
