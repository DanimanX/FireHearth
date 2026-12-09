/* ROM 0x06026D16 */
// @func 0x06026D16 DECOMPILED
#include "sh2.h"

#define G_060A47A4 (*(u32 *)0x060A47A4)
#define G_0609C1F0 (*(u32 *)0x0609C1F0)
#define G_0609C1F4 (*(u32 *)0x0609C1F4)

extern u32 FUN_06055d2c(u32 entry, u32 param);

/* Walks the 24-byte entries of the table at 0x25E00000, asking FUN_06055d2c
   whether an entry matches the given parameter.  On a match the entry's
   resolved address and its trailing word are stored at 0x0609C1F0/0x0609C1F4
   and the match result is returned; 0 is returned when nothing matched. */
u32 FUN_06026d16(u32 param)
{
    u8 *table_base;
    u32 entry_count;
    u32 entry_offset;
    u32 match;

    if (G_060A47A4 == 0)
        return 0;

    table_base = (u8 *)0x25E00000;
    entry_count = *(u32 *)(table_base + 16);
    entry_offset = 24;

    while (entry_count != 0) {
        match = FUN_06055d2c((u32)(table_base + entry_offset), param);
        if (match != 0) {
            G_0609C1F0 = 0x25E00000 + *(u32 *)(table_base + entry_offset + 16);
            G_0609C1F4 = *(u32 *)(table_base + entry_offset + 20);
            return match;
        }
        entry_offset += 24;
        entry_count--;
    }

    return 0;
}
