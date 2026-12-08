/* ROM 0x0600DC38 */
// @func 0x0600DC38 DECOMPILED
#include "sh2.h"

/* Tests whether the object at r4 is still "active".
 *
 *   mov #112,r0 / mov.l @(r0,r13),r14   -> child = obj->[0x70], null -> 0
 *   mov #92,r0 / mov.w @(r0,r14),r0     -> flags = child->[0x5C]
 *   tst #1                              -> bit 0 must be set for the first test
 *   pool 0x0600DCE8 = 0x0600C338        -> FUN_0600C338(child, obj), r5 = obj
 *   extu.w r4,r4 / add r3,r4            -> r3 = word 0x0600DCC8 = 0x2000
 *   mov.l 0x0600DCE0,r1 = 0x0000C000 / and r1,r4
 *   13 x `shar r4`                      -> (v & 0xC000) >> 13, 0..7
 *   pool 0x0600DCE4 = 0x06058160        -> byte table
 *   mov.b @(r0,r4),r3 / cmp/eq r3,r2    -> compare with obj->[24]
 *   pool 0x0600DCE4 = 0x06058160 and obj+24 come from the same listing.
 * If bit 0 is clear, or the byte does not match, the second test runs:
 *   mov.w @(92,child) / tst #32         -> bit 5 set -> 1, else 0.
 * The two `mov #1,r0` / `mov #0,r0` before the epilogue are the returns, so
 * the result is a 0/1 flag. */
extern u32 FUN_0600c338(u32 a, u32 b);

s32 FUN_0600dc38(u8 *obj)
{
    u32 child = *(vu32 *)(obj + 112);

    if (child == 0)
        return 0;
    if (*(vu16 *)(child + 92) & 1) {
        u32 v = FUN_0600c338(child, (u32)obj) & 0xFFFFu;

        v = (v + 0x2000u) & 0x0000C000u;
        v = v >> 13;
        if (*(vu8 *)(0x06058160u + v) == obj[24])
            return 1;
    }
    if (*(vu16 *)(child + 92) & 32)
        return 1;
    return 0;
}
