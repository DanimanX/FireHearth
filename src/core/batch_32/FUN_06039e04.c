/* ROM 0x06039E04 */
// @func 0x06039E04 DECOMPILED
#include "sh2.h"

#define G_060A1432 (*(u16 *)0x060A1432)
#define G_060A4CDC (*(u32 *)0x060A4CDC)
#define G_060A4CCE (*(u16 *)0x060A4CCE)

extern void FUN_060af756(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);

void FUN_06039e04(void)
{
    u16 *ptr_060A1432;
    u16 *ptr_06074810;
    u32 *ptr_060A4CDC;
    u16 *ptr_060A4CCE;
    u16 local_06039f02;
    u16 local_06039f04;
    u16 local_06039f06;
    u16 loop_counter;
    u16 table_index;
    u8 table_entry;
    u32 base_addr;
    u32 entry_addr;
    u32 entry_field_0;
    u32 entry_field_2;
    u32 entry_field_4;
    u32 entry_field_6;
    u32 call_arg0;
    u32 call_arg1;
    u32 call_arg2;
    u32 call_arg3;
    u32 call_arg4;
    u32 call_arg5;

    ptr_060A1432 = &G_060A1432;
    ptr_06074810 = (u16 *)0x06074810;
    ptr_060A4CDC = &G_060A4CDC;
    ptr_060A4CCE = &G_060A4CCE;
    local_06039f02 = *(u16 *)0x06039f02;
    local_06039f04 = *(u16 *)0x06039f04;
    local_06039f06 = *(u16 *)0x06039f06;
    loop_counter = 63;

    do {
        table_index = loop_counter;
        table_entry = ptr_06074810[62 + loop_counter];
        table_entry = table_entry & 63;
        base_addr = ptr_060A4CDC[table_index];
        entry_addr = base_addr + (table_index << 2);
        entry_field_0 = (base_addr + ((table_entry & 63) << 4)) + (table_entry << 4);
        entry_field_2 = *(u16 *)(entry_addr + 2);
        entry_field_4 = *(u16 *)(entry_addr + 4);
        entry_field_6 = *(u16 *)(entry_addr + 6);
        call_arg0 = entry_field_0 + loop_counter;
        call_arg1 = entry_field_2;
        call_arg2 = entry_field_4;
        call_arg3 = entry_field_6;
        call_arg4 = local_06039f04;
        call_arg5 = local_06039f06;
        FUN_060af756(call_arg0, call_arg1, call_arg2, call_arg3, call_arg4, call_arg5);
        loop_counter = loop_counter + 1;
        *ptr_060A1432 = *ptr_060A1432 + 1;
    } while (ptr_06074810[62 + loop_counter] != 0xFF);

    *ptr_060A4CCE = *ptr_060A4CCE + loop_counter;
}
