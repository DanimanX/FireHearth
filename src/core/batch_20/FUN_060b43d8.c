/* ROM 0x060B43D8 */
// @func 0x060B43D8 DECOMPILED
#include "sh2.h"

/* FUN_060B8BAE(i) returns slot i's handle (0 when the slot is empty);
 * FUN_060B817C(h) returns *h + 0x34 (see src/core/batch_11/FUN_060b432a.c),
 * i.e. a pointer into the record's field block. */
extern u32 FUN_060b8bae(u32 index);
extern u32 FUN_060b817c(u32 a0);

/* Clears word +8 of one record, or of every occupied record when a0 is null.
 *
 *   if (a0 == 0) {                        (`tst r4,r4`, `bf/s` with
 *                                          `mov #0,r13` in the delay slot)
 *       for (i = 0; i < 32; i++) {        (r14 = 0 .. 31, `cmp/ge` against
 *                                          `mov #32,r3`)
 *           h = FUN_060b8bae(i);
 *           if (h != 0)                   (`mov r0,r4; tst r4,r4; bt`)
 *               *(u32 *)(FUN_060b817c(h) + 8) = 0;
 *       }
 *   } else {
 *       *(u32 *)(FUN_060b817c(a0) + 8) = 0;
 *   }
 *
 * r13 (the zero) is set in the `bf/s` delay slot, so it is 0 on both paths.
 * The store is `mov.l r13,@(8,r4)` with r4 = r0, the value FUN_060b817c
 * returned. */
void FUN_060b43d8(u32 a0)
{
    s32 i;
    u32 h;
    u32 rec;

    if (a0 == 0) {
        for (i = 0; i < 32; i++) {
            h = FUN_060b8bae((u32)i);
            if (h != 0) {
                rec = FUN_060b817c(h);
                *(volatile u32 *)(rec + 8) = 0;
            }
        }
    } else {
        rec = FUN_060b817c(a0);
        *(volatile u32 *)(rec + 8) = 0;
    }
}
