/* Translation unit tu_060b82fc (0x060B82FC..0x060B8586) */
#include "sh2.h"

extern void FUN_060b82b6(u32 *handle);
extern void FUN_060bf7d8(u32 *handle);
extern u32 FUN_060b9a62(u32 *handle);
extern void FUN_060bf8ec(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

#define G_060C4754 (*(volatile u32 *)0x060C4754)

/* ROM 0x060B82FC */
// @func 0x060B82FC DECOMPILED
/* Flushes the queue and advances the state word at (*handle)+0x38 from 4 to 5.
 * The base (*handle) is read once, before the call, so the store at the end
 * uses the value captured on entry (add #52,r13 with r13 = *handle). */
void FUN_060b82fc(void **handle)
{
    u32 *sub = (u32 *)((u8 *)*handle + 52);

    ((void (*)(void **))0x060b82b6)(handle);
    if (sub[1] == 4)
        ((void (*)(void *))0x060bf7d8)(handle);
    sub[1] = 5;
}

/* ROM 0x060B8326 */
// @func 0x060B8326 DECOMPILED
/* Updates PCM stream playback state for handle: records the timestamp from
 * 0x060C4754, advances the consumed sample counter, computes the wrapped ring
 * buffer offset, transfers mono or stereo channels via FUN_060bf8ec, and sets
 * the active flag at offset +56. */
void FUN_060b8326(u32 *handle)
{
    u32 base;
    u32 sub;
    u32 fmt;
    u32 diff;
    u32 byte_diff;
    u32 buf_size;
    u32 buf_base;
    u32 write_ptr;
    u32 offset;
    u32 aligned;
    u32 step;

    base = *handle;
    fmt = *(volatile u32 *)(base + 0x140);
    sub = base + 52UL;

    FUN_060b82b6(handle);
    *(volatile u32 *)(sub + 0xE4) = G_060C4754;

    if (*(volatile u32 *)(sub + 108) != 0UL) {
        FUN_060bf7d8(handle);
        *(volatile u32 *)(sub + 0x90) += FUN_060b9a62(handle);

        diff = *(volatile u32 *)(sub + 0x88) - *(volatile u32 *)(sub + 0x90);
        if (*(volatile u8 *)(fmt + 38) == 8U) {
            byte_diff = diff;
        } else {
            byte_diff = diff << 1;
        }

        buf_size = *(volatile u32 *)(sub + 112);
        buf_base = *(volatile u32 *)(base + 32);
        write_ptr = *(volatile u32 *)(sub + 120);
        offset = ((write_ptr - byte_diff) - buf_base + (buf_size << 8)) % buf_size;

        aligned = *(volatile u32 *)(sub + 104) & ~3UL;
        if (*(volatile u8 *)(fmt + 37) == 1U) {
            FUN_060bf8ec(
                *(volatile u32 *)(sub + 92),
                aligned,
                *(volatile u32 *)(base + 32),
                *(volatile u32 *)(sub + 112),
                offset
            );
        } else {
            FUN_060bf8ec(
                *(volatile u32 *)(sub + 92),
                aligned,
                *(volatile u32 *)(base + 32),
                *(volatile u32 *)(sub + 112),
                offset
            );
            FUN_060bf8ec(
                *(volatile u32 *)(sub + 92),
                aligned,
                *(volatile u32 *)(sub + 116),
                *(volatile u32 *)(sub + 112),
                offset
            );
        }

        step = (u32)(((s32)offset >> 1) << 1);
        *(volatile u32 *)(sub + 120) -= step;
        if (*(volatile u32 *)(sub + 120) < *(volatile u32 *)(base + 32)) {
            *(volatile u32 *)(sub + 120) += (*(volatile u32 *)(sub + 112) & ~1UL);
        }
    }

    *(volatile u32 *)(sub + 4) = 1UL;
}
