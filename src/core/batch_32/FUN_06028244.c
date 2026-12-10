/* ROM 0x06028244 */
// @func 0x06028244 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b1bbc(u32 *ptr);

#define HIGH_WORK_RAM (*(u32 *)0x060BFBCC)
#define HIGH_WORK_RAM2 (*(u32 *)0x06068B0C)

/* Iterates over a table of 52 entries, calling a function on each entry's
   sub-fields and accumulating results. Returns 0 if no valid entry found. */
u32 FUN_06028244(u32 *param2, u32 *param1)
{
    u32 *table_base;
    u32 *table_size_ptr;
    u32 table_func;
    u32 loop_index;
    u32 entry_offset;
    u32 entry_base;
    u32 sub_ptr;
    u32 result_a;
    u32 result_b;
    u32 result_c;
    u32 result_d;
    u32 accumulated;
    u32 table_size;
    u32 check_val;

    table_func = 0x060B1BBC;
    table_size_ptr = (u32 *)0x060BFBCC;
    table_base = (u32 *)0x06068B0C;
    loop_index = 0;

    for (;;) {
        table_size = *(u16 *)table_size_ptr;
        entry_offset = (u32)(s16)loop_index;
        entry_base = (u32)(table_base + (table_size * 52));
        entry_base = entry_base + (entry_offset << 16);
        entry_base = entry_base + (entry_offset << 2);
        entry_base = entry_base + (entry_offset << 1);

        sub_ptr = *(u32 *)(entry_base + 16);
        result_a = FUN_060b1bbc((u32 *)(sub_ptr + 8));
        result_b = FUN_060b1bbc((u32 *)(sub_ptr + 12));
        result_c = FUN_060b1bbc((u32 *)(sub_ptr + 16));
        accumulated = result_a + result_c;
        result_d = FUN_060b1bbc((u32 *)(sub_ptr + 20));
        result_d = result_d + result_b;

        if ((u32)param2 >= accumulated) {
            check_val = *param1;
            if ((u32)param1 >= result_b) {
                check_val = accumulated;
                if ((u32)param2 >= check_val) {
                    check_val = *param1;
                    if (result_d >= check_val) {
                        return loop_index;
                    }
                }
            }
        }

        loop_index = loop_index + 1;

        table_size = *(u16 *)table_size_ptr;
        entry_offset = (u32)(s16)loop_index;
        entry_base = (u32)(table_base + (table_size * 52));
        entry_base = entry_base + (entry_offset << 16);
        entry_base = entry_base + (entry_offset << 2);
        entry_base = entry_base + (entry_offset << 1);

        if (*(u32 *)entry_base == 0) {
            return 0;
        }
    }
}
