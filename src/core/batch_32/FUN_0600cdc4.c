/* ROM 0x0600CDC4 */
// @func 0x0600CDC4 DECOMPILED
#include "sh2.h"

extern s16 FUN_0600ad84(s16);
extern s16 FUN_0600ada4(s16);

#define G_0600CEEE (*(s16 *)0x0600CEEE)
#define G_0600CEF0 (*(u16 *)0x0600CEF0)

void FUN_0600cdc4(s16 *out_x, s16 *out_y, s16 *out_w, s16 *out_h, s16 *param5, s16 *param6)
{
    s16 accumulator_x = 0;
    s16 accumulator_y = 0;
    s16 accumulator_w = 0;
    s16 accumulator_h = 0;
    s16 mask_value = G_0600CEEE;
    s16 *current_entry;

    do {
        s16 entry_x;
        s16 entry_y;
        s16 entry_w;
        s16 entry_h;
        s16 entry_mask;
        s16 computed_x;
        s16 computed_y;
        s16 offset_x;
        s16 offset_y;
        s16 transformed_x;
        s16 transformed_y;

        current_entry = *(s16 **)((u32)param5 + 20);
        entry_x = (s16)(*(u16 *)((u32)current_entry + 8) >> 16);
        entry_y = (s16)(*(u16 *)((u32)current_entry + 12) >> 16);
        entry_mask = *(s16 *)((u32)(*(s16 *)G_0600CEF0) + (u32)current_entry);
        entry_w = *(s16 *)((u32)current_entry + 68);
        entry_h = *(s16 *)((u32)current_entry + 70);
        offset_x = entry_mask & mask_value;
        offset_y = entry_w + offset_x;

        computed_x = FUN_0600ad84(offset_y) + entry_x;
        computed_y = FUN_0600ada4(offset_y) + entry_y;

        if (computed_x >= mask_value) {
            mask_value = computed_x;
        }
        if (computed_y > accumulator_y) {
            accumulator_y = computed_y;
        }
        if (computed_y >= mask_value) {
            mask_value = computed_y;
        }
        if (computed_x > accumulator_x) {
            accumulator_x = computed_x;
        }

        current_entry = current_entry + 8;
    } while (*(s16 *)((u32)current_entry + 4) >= 0);

    *out_x = mask_value;
    *out_y = accumulator_y;
    *out_w = mask_value;
    *out_h = accumulator_x;
}
