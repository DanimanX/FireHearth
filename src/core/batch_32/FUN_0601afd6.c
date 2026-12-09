/* ROM 0x0601AFD6 */
// @func 0x0601AFD6 DECOMPILED
#include "sh2.h"

extern void FUN_0601a86e(u32 param);

#define G_0609AC38 (*(u32 *)0x0609AC38)

/* Jump table at 0x0601B014: word offsets for indices 0..42 */
static const u16 jump_table[] = {
    0x00CA, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x0088, 0x00D0, 0x00D0, 0x0082,
    0x00D0, 0x00D0, 0x00D0, 0x0058, 0x006A,
    0x0070, 0x00D0, 0x00B8, 0x00D0, 0x00D0,
    0x00D0, 0x00A0, 0x00B2, 0x009A, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0
};

/* Target addresses for each jump table entry (relative to 0x0601B014) */
static const u16 target_offsets[] = {
    0x00CA, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x0088, 0x00D0, 0x00D0, 0x0082,
    0x00D0, 0x00D0, 0x00D0, 0x0058, 0x006A,
    0x0070, 0x00D0, 0x00B8, 0x00D0, 0x00D0,
    0x00D0, 0x00A0, 0x00B2, 0x009A, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0, 0x00D0, 0x00D0,
    0x00D0, 0x00D0, 0x00D0
};

void FUN_0601afd6(u32 index)
{
    u32 adjusted_index;
    u32 table_offset;
    u32 work_ram_base;
    u32 computed_addr;

    /* Load base address from HIGH_WORK_RAM pointer */
    work_ram_base = G_0609AC38;

    /* Compute adjusted index: index - 46 */
    adjusted_index = index - 46;

    /* Bounds check: if adjusted_index >= 43, skip to default */
    if (adjusted_index >= 43) {
        goto default_case;
    }

    /* Compute byte offset into jump table */
    table_offset = adjusted_index * 2;

    /* Dispatch through jump table */
    switch (adjusted_index) {
        case 0:
            computed_addr = work_ram_base + index;
            goto do_call;
        case 1:
            computed_addr = work_ram_base + index + 10;
            goto do_call;
        case 2:
            computed_addr = work_ram_base + index + 11;
            goto do_call;
        case 3:
            computed_addr = work_ram_base + index + 12;
            goto do_call;
        case 4:
            computed_addr = work_ram_base + index + 13;
            goto do_call;
        case 5:
            computed_addr = work_ram_base + index + 14;
            goto do_call;
        case 6:
            computed_addr = work_ram_base + index + 16;
            goto do_call;
        case 7:
            computed_addr = work_ram_base + index + 17;
            goto do_call;
        case 8:
            computed_addr = work_ram_base + index + 18;
            goto do_call;
        case 9:
            computed_addr = work_ram_base + index + 19;
            goto do_call;
        default:
            goto default_case;
    }

default_case:
    /* Call FUN_0601a86e with (index - 46) */
    FUN_0601a86e(adjusted_index);
    return;

do_call:
    /* Call FUN_0601a86e with computed address */
    FUN_0601a86e(computed_addr);
    return;
}
