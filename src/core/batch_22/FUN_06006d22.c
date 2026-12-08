/* ROM 0x06006D22 */
// @func 0x06006D22 DECOMPILED
#include "sh2.h"

/* Polls a 12-byte scratch record up to five times and reports whether the
 * record whose low nibble matches `id` was found (1) or a hard error occurred
 * (0).
 *
 * Evidence:
 *   frame: add #-16,r15, `mov.l r4,@r15` saves the id, the callee buffer is
 *   r15+4 (12 bytes).
 *   pool 0x06006DA4 = 0x060B242E is called with r4 = buf (`mov r15,r4` /
 *   `add #4,r4`).
 *   `cmp/eq #-8,r0` + `bt/s` -> result -8 means "keep polling" (continue).
 *   `tst r4,r4` + `bt` -> result 0 is the only success case, anything else
 *   returns 0.
 *   `mov.b @r4,r4` / `extu.b` / `and r13,r4` (r13 = 15) / `cmp/eq r3,r4`
 *   compares (buf[0] & 15) with the saved id and returns 1 on a match.
 *   r12 = 5 and `cmp/ge r12,r14` / `bf` drive the five-iteration loop; falling
 *   out of the loop reaches `mov #1,r0`, i.e. "not found" also returns 1.
 */
extern s32 FUN_060b242e(void *buf);

u32 FUN_06006d22(u32 id)
{
    u8 buf[12];
    u32 i;

    for (i = 0; i < 5; i++) {
        s32 r = FUN_060b242e(buf);

        if (r == -8)
            continue;
        if (r != 0)
            return 0;
        if ((u32)(buf[0] & 15) == id)
            return 1;
    }
    return 1;
}
