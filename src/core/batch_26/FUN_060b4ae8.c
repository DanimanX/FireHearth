/* ROM 0x060B4AE8 */
// @func 0x060B4AE8 DECOMPILED
#include "sh2.h"

/* Guarded wrapper around FUN_060b5a50 (the field getter in this directory):
 *
 *   if (obj == 0) { FUN_060b553a(-11); return; }    -- -11 = EINVAL-ish
 *   FUN_060b5a50(obj + 12, 0, 0, out1, out2, out3, 0, &status);
 *   if (status & 8)
 *       if (status & 16)
 *           *out1 = 0;
 *   FUN_060b553a(0);
 *
 * Argument mapping, from the pushes at 0x060B4B0E-0x060B4B1A: the routine
 * spills r5/r6/r7 into its 20-byte frame, pushes (frame, 0, r7, r6) and loads
 * r7 = r5, r4 = obj+12 just before the `jsr`, so the callee sees
 * (obj+12, 0, 0, a1, a2, a3, 0, &status), where the frame word at sp+0 becomes
 * the getter's 8th argument.  The two `tst #8/#16` tests after the call read it
 * back (`mov.l @r15,r0`); it is written only by the callee.
 *
 * The `bra` pair around the store (0x060B4B2A/0x060B4B34) shows the source had
 * nested ifs, which is kept below. */
extern void FUN_060b5a50(u8 *obj, u32 *r5, u32 *r6, u32 *r7,
                         u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8);
extern void FUN_060b553a(s32 code);

void FUN_060b4ae8(u8 *obj, u32 *a1, u32 *a2, u32 *a3)
{
    u32 status;

    if (obj == 0) {
        FUN_060b553a(-11);
        return;
    }
    FUN_060b5a50(obj + 12, (u32 *)0, (u32 *)0, a1, a2, a3, (u32 *)0,
                 &status);
    if (status & 8) {
        if (status & 16)
            *a1 = 0;
    }
    FUN_060b553a(0);
}
