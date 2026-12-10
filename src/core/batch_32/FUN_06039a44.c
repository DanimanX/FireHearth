/* ROM 0x06039A44 */
// @func 0x06039A44 DECOMPILED
#include "sh2.h"

#define G_060A1432 (*(u16 *)0x060A1432)
#define G_0607480C ((u8 *)0x0607480C)
#define G_060A4CE0 (*(u32 *)0x060A4CE0)
#define G_060AF756 ((void (*)(u32, u32, u32, u32, u32, u32))0x060AF756)

void FUN_06039a44(void)
{
    u16 work_val;
    u16 mask_a;
    u16 mask_b;
    u32 index;
    u32 *base_table;
    u32 *entry;
    u32 entry_field0;
    u32 entry_field2;
    u32 entry_field4;
    u32 entry_field6;
    u32 flag_byte;
    u32 result;
    u32 counter;

    work_val = G_060A1432;
    mask_a = 0xF003;
    mask_b = 0xC84C;
    counter = 63;

    base_table = (u32 *)G_060A4CE0;
    index = (u32)(work_val & 0xFFFF);
    index = index << 2;
    entry = base_table + (index >> 2);
    entry = entry + (entry[0] << 2);

    entry_field0 = entry[0];
    entry_field2 = entry[2] & 0xFFFF;
    entry_field4 = entry[4];
    entry_field6 = entry[6];

    flag_byte = G_0607480C[index & 0xFF];
    result = (flag_byte & counter) << 2;
    result = result << 2;
    result = (result & mask_a) | mask_b;

    G_060AF756(entry_field0, entry_field2, entry_field4, entry_field6, result, work_val);
}
