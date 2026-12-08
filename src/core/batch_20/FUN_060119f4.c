/* ROM 0x060119F4 */
// @func 0x060119F4 DECOMPILED
#include "sh2.h"

extern void FUN_0601959e(s16 index);
extern void FUN_0600f9f4(s32 a, s32 b);
extern void FUN_0600fcd0(s32 value);

/* Calls FUN_0601959e for the indices 0, 1 and 2, then FUN_0600f9f4(1, 3),
 * then hands 57 (0x39) to FUN_0600fcd0 as a tail call (`jmp @r3`, with the
 * r14 restore in its delay slot).
 *
 * The loop counter lives in r14 and is narrowed with `exts.w` both at the
 * call site (`mov r14,r4` would not sign-extend, so the listing shows
 * `exts.w r14,r4` in each `jsr` delay slot) and for the limit test against
 * r13 = 3, which is a signed `cmp/ge`. The three calls are unrolled in pairs
 * with the increment between them, i.e. plain `for (i = 0; i < 3; i++)`. */
void FUN_060119f4(void)
{
    s16 i;

    for (i = 0; i < 3; i++)
        FUN_0601959e(i);

    FUN_0600f9f4(1, 3);
    FUN_0600fcd0(57);
}
