/* ROM 0x0600D498 */
// @func 0x0600D498 DECOMPILED
#include "sh2.h"

/* FUN_060B1BBC is `mov r4,r0; rts; shll16 r0`, i.e. `(u32)v << 16`. */
extern s32 FUN_060b1bbc(u32 v);

/* Builds a 16.16 coordinate out of the high half of `value` and the low
 * half of `low`, with the mode byte (`exts.b r6,r0`) choosing the direction:
 *
 *   base = value & 0xFFFF0000            (pool 0xFFFF0000)
 *   low  = low + 1                       (`add #1,r13`, always executed)
 *   mode 0 or 3: return base + FUN_060b1bbc(low)
 *   mode 1 or 2: return base - FUN_060b1bbc(low)
 *   anything else: fall through with r0 still holding the mode byte, i.e.
 *   the sign-extended mode.
 *
 * The `bt/s` that selects mode 0 has `add #1,r13` in its delay slot, so the
 * increment happens on every path; the 0/3 and 1/2 pairs share one body each
 * (the 3 and 2 comparisons branch to the same addresses as 0 and 1). */
s32 FUN_0600d498(u32 value, u32 low, s8 mode)
{
    u32 base = value & 0xFFFF0000u;
    u32 next = low + 1;

    if (mode == 0)
        return (s32)(base + (u32)FUN_060b1bbc(next));
    if (mode == 1 || mode == 2)
        return (s32)(base - (u32)FUN_060b1bbc(next));
    if (mode == 3)
        return (s32)(base + (u32)FUN_060b1bbc(next));
    return mode;
}
