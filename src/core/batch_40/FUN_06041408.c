/* ROM 0x06041408 */
// @func 0x06041408 DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(s32 slot);
extern void FUN_060af756(s32 slot, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u16 FUN_060afa2c(s32 slot);
extern void FUN_060a99dc(void *dst, u32 src, s32 arg2);
extern void FUN_060b0514(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 arg5, u32 arg6);

#define G_060A6B4C (*(volatile u32 *)0x060A6B4C)
#define G_060A6B4A (*(volatile s16 *)0x060A6B4A)

/* Iterates over 3 groups (stride 0xA0) starting at 0x060A6968; when a group's
 * dirty flag at +0x9C is set, uploads its sprite textures to VDP1 VRAM
 * (0x05C00000) and clears unused slots up to 8, while submitting draw commands
 * via FUN_060b0514. */
void FUN_06041408(void)
{
    u32 group;
    u32 item;
    s32 slot;
    s32 count;
    s32 rem;
    s32 param_step;
    u16 group_idx;
    s16 slot_off;
    u16 vram_off;

    if (G_060A6B4C == 0UL) {
        return;
    }

    group = 0x060A6968UL;
    param_step = 0;
    slot_off = 0;

    for (group_idx = 0; group_idx < 3U; group_idx++) {
        slot = (s32)G_060A6B4A + (s32)slot_off;
        item = group + 24UL;
        count = (s32)(*(volatile s16 *)(group + 22));

        while (count != 0) {
            if (*(volatile s8 *)(group + 0x9C) != 0) {
                FUN_060af91c(slot);
                FUN_060af756(
                    slot,
                    32,
                    0x5300,
                    (s32)(*(volatile s16 *)(item + 4)),
                    (s32)(*(volatile s16 *)(item + 6)),
                    0
                );
                vram_off = FUN_060afa2c(slot);
                FUN_060a99dc(
                    (void *)(0x05C00000UL + ((u32)vram_off << 3)),
                    *(volatile u32 *)(item + 12),
                    param_step
                );
            }
            FUN_060b0514(
                0x03BF,
                ((s32)(*(volatile s16 *)(item + 8))) << 4,
                0x08A0,
                0x5300,
                slot,
                item,
                0x0000FFFFUL
            );
            slot++;
            item += 16UL;
            count--;
        }

        if (*(volatile s8 *)(group + 0x9C) != 0) {
            *(volatile u8 *)(group + 0x9C) = 0;
            rem = 8 - (s32)(*(volatile s16 *)(group + 22));
            while (rem != 0) {
                FUN_060af91c(slot);
                slot++;
                rem--;
            }
        }

        group += 0x00A0UL;
        slot_off = (s16)(slot_off + 8);
        param_step += 32;
    }
}
