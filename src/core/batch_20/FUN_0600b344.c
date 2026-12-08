/* ROM 0x0600B344 */
// @func 0x0600B344 DECOMPILED
#include "sh2.h"

/* FUN_060B1BC4 is 8 bytes: `mov r4,r0; shlr16 r0; rts; exts.w r0,r0`, i.e.
 * it returns the sign-extended high half of its argument. */
extern s32 FUN_060b1bc4(s32 v);

#define G_060A1458 (*(volatile u32 *)0x060A1458)
#define G_060A145C (*(volatile u32 *)0x060A145C)

/* Range test for a placed object: both coordinate deltas, computed in 16.16
 * fixed point against the camera origin pair at 0x060A1458/0x060A145C, must
 * fall inside the visible window before the routine clears bit 0 of the
 * status word at +110 (0x6E) and reports success.
 *
 *   word[+0x6E] &= 0xFFFE                        (pool 0x0000FFFE)
 *   dx = (s16)FUN_060b1bc4(p[2] - camera_x)      (p[2] = word at +8)
 *   dy = (s16)FUN_060b1bc4(p[3] - camera_y)      (p[3] = word at +12)
 *   dx < -128  or dx > 0x1C0 -> return 0         (`mov #-128,r6`,
 *                                                 cmp/ge, then `cmp/gt`
 *                                                 against pool 0x01C0)
 *   dy < -128  or dy > 0x160 -> return 0         (cmp/gt against pool
 *                                                 0x0160)
 *   word[+0x6E] |= 1; return 1
 *
 * The first result is narrowed with `mov.w r0,@r15` and read back with
 * `mov.w @r15,r4`, so it is a signed halfword; the second one is narrowed by
 * `exts.w r5,r4`. Both limits (`mov #-128,r6`, pools 0x01C0 and 0x0160) are
 * visible in the listing. The return type is s32 because both exits load a
 * 32-bit constant into r0 (`mov #0,r0` / `mov r3,r0`). */
s32 FUN_0600b344(u8 *p)
{
    s16 dx;
    s16 dy;

    *(volatile u16 *)(p + 110) =
        (u16)(*(volatile u16 *)(p + 110) & 0xFFFEu);

    dx = (s16)FUN_060b1bc4((s32)(*(volatile u32 *)(p + 8) - G_060A1458));
    dy = (s16)FUN_060b1bc4((s32)(*(volatile u32 *)(p + 12) - G_060A145C));

    if (dx < -128)
        return 0;
    if (dx > 0x1C0)
        return 0;
    if (dy < -128)
        return 0;
    if (dy > 0x160)
        return 0;

    *(volatile u16 *)(p + 110) = (u16)(*(volatile u16 *)(p + 110) | 1);
    return 1;
}
