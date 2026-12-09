/* ROM 0x060051CC */
// @func 0x060051CC DECOMPILED
#include "sh2.h"

#define G_060052E2 (*(u16 *)0x060052E2)
#define G_060052E4 (*(u16 *)0x060052E4)
#define G_060052E8 (*(u32 *)0x060052E8)
#define G_060052EC (*(u32 *)0x060052EC)
#define G_060052F0 (*(u32 *)0x060052F0)
#define G_060052F4 (*(u32 *)0x060052F4)
#define G_060052F8 (*(u32 *)0x060052F8)
#define G_060052FC (*(u32 *)0x060052FC)
#define G_06005300 (*(u32 *)0x06005300)

extern u32 FUN_06006664(u32);
extern void FUN_06042e00(u32);
extern void FUN_06042e04(u32);
extern u32 FUN_06055fbc(u32);

/* First half: allocates a node via FUN_06006664, stores it in the global table,
   and returns the node pointer. */
u32 FUN_060051cc(u32 *param_r4)
{
    u32 alloc_result;
    u32 table_base;
    u32 node_index;
    u32 node_size;
    u32 node_ptr;
    u32 table_entry;

    node_size = G_060052E2;
    table_base = G_060052E8;
    node_index = (u32)(s8)*(u8 *)(table_base + (u32)param_r4);

    alloc_result = FUN_06006664(node_index * node_size);

    if (alloc_result == 0) {
        FUN_06042e00(G_060052F0);
        FUN_06042e04(G_060052F8);
    }

    table_entry = G_060052FC;
    node_ptr = (u32)param_r4;
    node_ptr = node_ptr * 4;
    node_ptr = node_ptr + (u32)param_r4;
    node_ptr = node_ptr * 4;
    node_ptr = (u32)(s8)(s8)node_ptr;
    table_entry = table_entry + node_ptr;
    *(u32 *)table_entry = alloc_result;

    return alloc_result;
}

/* Second half: builds a linked list of nodes for a given index. */
u32 FUN_060051cc_part2(u32 param_r4)
{
    u32 table_base;
    u32 node_size;
    u32 alloc_result;
    u32 node_ptr;
    u32 table_entry;
    u32 list_head;
    u32 current;
    u32 count;
    u32 limit;
    u32 i;
    u32 table_ptr;
    u32 next_offset;
    u32 temp;

    node_size = G_060052E2;
    table_base = G_060052E8;
    list_head = param_r4;
    table_entry = G_060052FC;
    count = (u32)param_r4;
    count = count * 4;
    count = count + param_r4;
    count = count * 4;
    count = (u32)(s8)(s8)count;
    table_entry = table_entry + count;

    alloc_result = FUN_06055fbc(*(u32 *)table_entry);
    node_ptr = alloc_result;

    *(u32 *)(table_entry + 4) = alloc_result;
    alloc_result = node_ptr;
    *(u32 *)(alloc_result + 4) = alloc_result;

    table_ptr = *(u32 *)(table_entry + 4);
    *(u32 *)(table_ptr + 8) = table_ptr;

    *(u8 *)(table_ptr + 15) = (u8)param_r4;

    current = node_ptr + node_size;
    *(u32 *)(table_entry + 8) = current;

    count = node_size * (u32)(s8)*(u8 *)(table_base + (u32)param_r4);
    limit = count - 1;
    i = 1;

    *(u32 *)(table_entry + 12) = current;

    if ((s32)i >= (s32)limit) {
        goto done_loop;
    }

    do {
        i = i + 1;
        temp = current + node_size;
        *(u32 *)(current + 4) = temp;
        current = current + node_size;
    } while ((s32)i < (s32)limit);

done_loop:
    table_ptr = *(u32 *)(table_entry + 4);
    *(u32 *)(current + 4) = table_ptr;

    next_offset = G_060052E4;
    count = count + next_offset;
    *(u8 *)(table_entry + 16) = (u8)count;
    *(u8 *)(table_entry + 17) = (u8)1;

    return alloc_result;
}
