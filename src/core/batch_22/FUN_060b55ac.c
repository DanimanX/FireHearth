/* ROM 0x060B55AC */
// @func 0x060B55AC DECOMPILED
#include "sh2.h"

/* Registers a request: FUN_060b5578 is asked about the descriptor for `value`
 * and, when it reports -1 (not known yet), `value` is appended to the pending
 * list.
 *
 * Evidence:
 *   frame: `add #-4,r15` / `mov.l r4,@r15` keeps the argument; `bsr
 *   0x60B5578` with `mov.l r4,@r15` in the delay slot.
 *   `cmp/eq #-1,r0` / `bf/s 0x60B55D6` skips the whole insert when the answer
 *   is not -1; `mov r0,r4` in the delay slot keeps the answer, which is still
 *   in r0 at the `rts` (no later write to r0).
 *   pool 0x060B55E0 = 0x060C46C8 is dereferenced and `add #52,r4` biases it;
 *   `mov #96,r0` / `mov.l @(r0,r4),r3` is the count at +96, `shll2` scales it,
 *   `add r2,r3` (r2 = r4) forms base + count*4, and the argument from the
 *   frame is stored there with `mov.l r1,@r3`.
 *   The same count word is then reloaded, incremented and stored back. */
extern s32 FUN_060b5578(u32 value);

#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

s32 FUN_060b55ac(u32 value)
{
    s32 result = FUN_060b5578(value);

    if (result == -1) {
        u32 *p = (u32 *)(G_060C46C8 + 52);

        p[p[24]] = value; /* count lives at byte offset 96 = word 24 */
        p[24] = p[24] + 1;
    }

    return result;
}
