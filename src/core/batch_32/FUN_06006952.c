/* ROM 0x06006952 */
// @func 0x06006952 DECOMPILED
#include "sh2.h"

#define G_060A1432 (*(u16 *)0x060A1432)

extern void FUN_06055F78(u32, u32);
extern void FUN_060B4C60(u32, u32, u32, u32);
extern void FUN_06006A02(u32 *);

void FUN_06006952(u32 *descriptor, u32 param_r5, u32 param_r6)
{
    u32 amount_to_move;
    u32 source_ptr;
    u32 dest_ptr;
    u32 remaining;
    u32 offset;
    u32 block_size;
    u32 shift_count;

    amount_to_move = param_r6;
    source_ptr = (u32)descriptor;
    dest_ptr = param_r5;

    if (amount_to_move <= *(s32 *)(descriptor + 4)) {
        FUN_06055F78(amount_to_move, param_r5);
        remaining = *(s32 *)(descriptor + 4) - amount_to_move;
        *(s32 *)(descriptor + 4) = remaining;
        *(s32 *)descriptor = *(s32 *)descriptor + amount_to_move;
    } else {
        offset = 0;
        if (amount_to_move > 0) {
            remaining = *(s32 *)(descriptor + 4);
            dest_ptr = dest_ptr + remaining;
            amount_to_move = amount_to_move - remaining;
            offset = remaining;
        } else {
            remaining = amount_to_move;
        }

        block_size = remaining;
        if (block_size >= 0) {
            block_size = block_size + (s32)G_060A1432;
        }
        shift_count = 0;
        while (block_size != 0) {
            block_size = block_size >> 1;
            shift_count++;
        }

        if (shift_count != 0) {
            shift_count = shift_count << 12;
            FUN_060B4C60(shift_count, dest_ptr, *(s32 *)(descriptor + 12), 0);
            dest_ptr = dest_ptr + shift_count;
            amount_to_move = amount_to_move - shift_count;
            offset = offset + shift_count;
        }

        FUN_06006A02(descriptor);
        FUN_06055F78(amount_to_move, param_r5);
        offset = offset + amount_to_move;
        remaining = *(s32 *)(descriptor + 4) - amount_to_move;
        *(s32 *)(descriptor + 4) = remaining;
        *(s32 *)descriptor = *(s32 *)descriptor + amount_to_move;
    }
}
