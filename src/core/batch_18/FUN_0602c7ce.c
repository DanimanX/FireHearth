/* ROM 0x0602C7CE */
// @func 0x0602C7CE DECOMPILED
#include "sh2.h"

extern u32 FUN_060b30a0(u32 a, u32 b, u32 c);

/* Retries a byte-level test up to 100 times.
 *
 * Frame: sp+4 = (u8)r4, sp+0 = (u8)r5 (`mov.b r0,@(4,r15)` / `mov.b r5,@r15`),
 * so only the low bytes of the two arguments matter; both are reloaded with
 * `mov.b`, i.e. sign-extended, into r5 (from sp+4) and r6 (from sp+0), and
 * passed with r4 = 0 (`mov #0,r4` in the `jsr` delay slot).
 * The counter r13 starts at 0 and is compared with r14 = 100 (`mov #100,r14`
 * / `cmp/ge` / `bt/s`), the `add #1,r13` sitting in the branch delay slot, so
 * at most 100 calls are made.  The loop repeats while the low byte of the
 * result is non-zero (`extu.b r0,r0` / `tst` / `bf`), and stops on a zero
 * result.  r0 is never set for the return value, so the routine is void. */
void FUN_0602c7ce(u8 a, u8 b)
{
    s32 i;

    for (i = 0; i < 100; i++) {
        if ((u8)FUN_060b30a0(0, (u32)(s32)(s8)a, (u32)(s32)(s8)b) == 0u)
            break;
    }
}
