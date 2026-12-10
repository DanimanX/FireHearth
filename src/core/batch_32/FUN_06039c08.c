/* ROM 0x06039C08 */
// @func 0x06039C08 DECOMPILED
#include "sh2.h"

#define G_060A1432 (*(u16 *)0x060A1432)
#define G_06074810 (*(u32 *)0x06074810)
#define G_060AF756 (*(u32 *)0x060AF756)
#define G_060A4CDC (*(u32 *)0x060A4CDC)
#define G_060A4CCE (*(u32 *)0x060A4CCE)
#define G_06039DB0 (*(u16 *)0x06039DB0)
#define G_06039DB2 (*(u16 *)0x06039DB2)
#define G_06039DB4 (*(u16 *)0x06039DB4)
#define G_06039DB6 (*(u16 *)0x06039DB6)

extern u32 FUN_060af756(u32, u32, u32, u32, u32, u32, u32, u32);

/* Processes texture map entries in groups of 3, then handles two final entries. */
void FUN_06039c08(void)
{
    u16 *counter_ptr;
    u32 *table_base;
    u32 callback_func;
    u32 *data_ptr;
    u16 mask_a;
    u16 mask_b;
    u32 entry_index;
    u32 i;
    u32 entry_addr;
    u32 sub_entry;
    u32 data_offset;
    u32 byte_offset;
    u32 palette_idx;
    u32 palette_base;
    u32 arg0;
    u32 arg1;
    u32 arg2;
    u32 arg3;
    u32 arg4;
    u32 arg5;
    u32 arg6;
    u32 arg7;
    u32 result;

    entry_index = 0;
    counter_ptr = &G_060A1432;
    callback_func = G_060AF756;
    data_ptr = &G_060A4CDC;
    mask_a = G_06039DB0;
    mask_b = G_06039DB2;

    /* Process entries 0, 1, 2 in a loop */
    do {
        /* Compute entry address from index */
        table_base = (u32 *)*data_ptr;
        entry_addr = (u32)(table_base + (entry_index << 2));
        sub_entry = *(u32 *)(entry_addr + 56);
        sub_entry = (sub_entry >> 2) << 2;
        sub_entry = (u32)(sub_entry + table_base);

        /* Compute data offset from sub_entry */
        data_offset = sub_entry + 16;
        arg0 = *(u16 *)(sub_entry + 2);
        arg0 = (u16)arg0;
        data_offset = data_offset + (arg0 << arg0);

        /* Compute palette index */
        byte_offset = entry_index + G_06074810;
        palette_idx = *(u8 *)(byte_offset + 14);
        palette_idx = palette_idx & 63;
        palette_idx = palette_idx << 2;
        palette_idx = palette_idx << 2;
        palette_idx = palette_idx & mask_b;
        palette_idx = palette_idx | mask_a;

        /* Get callback arguments */
        arg1 = *(u16 *)(counter_ptr + 4);
        arg2 = *(u16 *)(counter_ptr + 6);
        arg3 = entry_index;
        arg4 = 0;
        arg5 = data_offset;
        arg6 = palette_idx;
        arg7 = *(u16 *)(counter_ptr + 12);

        /* Call the callback */
        result = FUN_060af756(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        data_offset = data_offset + result;

        /* Increment counter */
        *counter_ptr = *counter_ptr + 1;
        entry_index = entry_index + 1;
    } while (entry_index < 48);

    /* Process entry 48 */
    table_base = (u32 *)*data_ptr;
    entry_addr = (u32)(table_base + (G_06039DB4 << 2));
    sub_entry = *(u32 *)entry_addr;
    sub_entry = (sub_entry >> 2) << 2;
    sub_entry = (u32)(sub_entry + table_base);

    data_offset = sub_entry + 16;
    arg0 = *(u16 *)(sub_entry + 2);
    arg0 = (u16)arg0;
    data_offset = data_offset + (arg0 << arg0);

    byte_offset = entry_index + G_06074810;
    palette_idx = *(u8 *)(byte_offset + 102);
    palette_idx = palette_idx & 63;
    palette_idx = palette_idx << 2;
    palette_idx = palette_idx << 2;
    palette_idx = palette_idx & mask_b;
    palette_idx = palette_idx | mask_a;

    arg1 = *(u16 *)(counter_ptr + 4);
    arg2 = *(u16 *)(counter_ptr + 6);
    arg3 = entry_index;
    arg4 = 0;
    arg5 = data_offset;
    arg6 = palette_idx;
    arg7 = *(u16 *)(counter_ptr + 12);

    result = FUN_060af756(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    data_offset = data_offset + result;

    *counter_ptr = *counter_ptr + 1;
    entry_index = entry_index + 1;

    /* Process entry 49 */
    table_base = (u32 *)*data_ptr;
    entry_addr = (u32)(table_base + (G_06039DB6 << 2));
    sub_entry = *(u32 *)entry_addr;
    sub_entry = (sub_entry >> 2) << 2;
    sub_entry = (u32)(sub_entry + table_base);

    data_offset = sub_entry + 16;
    arg0 = *(u16 *)(sub_entry + 2);
    arg0 = (u16)arg0;
    data_offset = data_offset + (arg0 << arg0);

    byte_offset = entry_index + G_06074810;
    palette_idx = *(u8 *)(byte_offset + 103);
    palette_idx = palette_idx & 63;
    palette_idx = palette_idx << 2;
    palette_idx = palette_idx << 2;
    palette_idx = palette_idx & mask_b;
    palette_idx = palette_idx | mask_a;

    arg1 = *(u16 *)(sub_entry + 6);
    arg2 = *(u16 *)(sub_entry + 4);
    arg3 = entry_index;
    arg4 = 0;
    arg5 = data_offset;
    arg6 = palette_idx;
    arg7 = *(u16 *)(counter_ptr + 20);

    result = FUN_060af756(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    data_offset = data_offset + result;

    *counter_ptr = *counter_ptr + 1;
    entry_index = entry_index + 1;

    /* Final operation with G_060A4CCE */
    table_base = (u32 *)G_060A4CCE;
    arg0 = *(u16 *)table_base;
}
