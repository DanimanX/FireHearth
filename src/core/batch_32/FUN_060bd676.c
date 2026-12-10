/* ROM 0x060BD676 */
// @func 0x060BD676 DECOMPILED
#include "sh2.h"

extern u32 FUN_060be400(u32 *src, u32 *dst, u32 count, u32 param4, u32 param5, u32 param6);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060bd810(u32 param);

#define G_060BD778 (*(u16 *)0x060BD778)
#define G_060BD77A (*(u16 *)0x060BD77A)
#define G_060BD836 (*(u16 *)0x060BD836)
#define G_060BD838 (*(u16 *)0x060BD838)
#define G_060BD83A (*(u16 *)0x060BD83A)

/* Processes work RAM entries, calling FUN_060be400 for valid entries
   and copying data for others. */
void FUN_060bd676(u32 *p_output, u32 *p_arg1, u32 *p_arg2, u32 *p_arg3, u8 byte_val)
{
    u32 *work_base;
    u32 *entry;
    s32 entry_index;
    s32 entry_count;
    s32 copy_index;
    s32 default_val;
    s32 result;
    u32 *process_fn;
    s32 offset;
    s32 field_a;
    s32 field_b;
    s32 field_c;
    s32 temp;

    process_fn = (u32 *)0x060BE400;
    default_val = 2;
    copy_index = 1;
    work_base = (u32 *)0x060C47F8;
    entry_index = 0;

    goto loop_check;

loop_body:
    entry = work_base + G_060BD778 + (entry_index * 12);
    field_a = entry[1];

    if (field_a == -2) {
        copy_index = 0;
        field_b = default_val;
    } else {
        copy_index = copy_index;
        field_b = entry[1];
    }

    entry = work_base + G_060BD778 + (entry_index * 12);
    field_c = entry[2];

    if (field_c == -2) {
        copy_index = copy_index | default_val;
        entry = work_base + G_060BD778 + (entry_index * 12);
        field_c = entry[2];
    }

    entry = work_base + G_060BD778 + (entry_index * 12);
    result = FUN_060be400(entry, p_arg1, (u32)p_arg2, (u32)p_arg3, field_b, field_c);

    if (result != 0) {
        goto loop_check;
    }

    FUN_060bd8ba();
    (*p_output)++;
    entry_index++;

loop_check:
    entry_count = work_base[G_060BD77A >> 2];
    if (entry_index < entry_count) {
        goto loop_body;
    }

    entry_count = work_base[G_060BD77A >> 2];
    if (entry_index >= entry_count) {
        work_base[G_060BD77A >> 2] = 0;
        goto call_final;
    }

    {
        s32 copy_src;
        s32 copy_dst;
        s32 copy_count;

        copy_count = work_base[G_060BD838 >> 2];
        if (entry_index >= copy_count) {
            goto call_final;
        }

        do {
            offset = G_060BD836;
            field_a = entry_index * 12;
            field_b = copy_index * 12;
            field_c = entry_index * 12;

            temp = (s32)(work_base + offset + field_a);
            entry = work_base + offset + field_b;
            work_base[offset + field_b + 0] = work_base[offset + field_c + 0];
            work_base[offset + field_b + 4] = work_base[offset + field_c + 4];
            work_base[offset + field_b + 8] = work_base[offset + field_c + 8];

            entry_index++;
            copy_index++;

            copy_count = work_base[G_060BD838 >> 2];
        } while (entry_index < copy_count);

        work_base[G_060BD838 >> 2] = copy_index;
    }

call_final:
    FUN_060bd810(64);

    if (work_base[G_060BD838 >> 2] == 0) {
        work_base[G_060BD83A >> 2] = 0;
    }
}
