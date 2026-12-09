/* ROM 0x060BCE5C */
// @func 0x060BCE5C DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM (*(u32 *)0x060C47F8)

extern u32 FUN_060be362(u32 a, u32 b);
extern u32 FUN_060be280(u32 a);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060be1c0(u32 a, u32 b);
extern u32 FUN_06055c34(u32 a, u32 b, u32 c);
extern u32 FUN_060bd810(u32 a);

void FUN_060bce5c(u32 *p_output_count)
{
    u32 *work_base = (u32 *)HIGH_WORK_RAM;
    u32 item_index = 0;
    u32 state_val;
    u32 entry_addr;
    u32 entry_field0;
    u32 entry_field8;
    u32 entry_field12;
    u32 byte_val;
    u32 result;
    u32 copy_idx;
    u32 total_items;
    u32 copied_count;

    copied_count = 0;

    do {
        state_val = work_base[22];

        if (state_val == 1) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            byte_val = *(u8 *)(entry_addr + 1);
            result = FUN_060be362(entry_field0, byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            work_base[22] = 2;
        }

        state_val = work_base[22];

        if (state_val == 2) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            byte_val = *(u8 *)entry_field0;
            result = FUN_060be280(byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            entry_field12 = *(u32 *)(entry_addr + 12);
            if (entry_field12 != 0) {
                work_base[22] = 3;
            } else {
                work_base[22] = 1;
            }
        }

        state_val = work_base[22];

        if (state_val == 3) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            entry_field8 = *(u32 *)(entry_field0 + 8);
            byte_val = *(u8 *)entry_field0;
            result = FUN_060be1c0(entry_field8, byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            work_base[22] = 1;
        }

        item_index = item_index + 1;
        total_items = work_base[21];
    } while ((s32)item_index < (s32)total_items);

done:
    total_items = work_base[21];
    if ((s32)item_index < (s32)total_items) {
        copy_idx = 0;
        do {
            FUN_06055c34(
                (u32 *)(92 + copy_idx * 16),
                (u32 *)(92 + item_index * 16),
                16
            );
            item_index = item_index + 1;
            copy_idx = copy_idx + 1;
            total_items = work_base[21];
        } while ((s32)item_index < (s32)total_items);
        work_base[21] = copy_idx;
    } else {
        work_base[21] = 0;
    }

    result = FUN_060bd810(64);
    if (result != 0) {
        if (work_base[21] == 0) {
            work_base[22] = 0;
        }
    }
}
