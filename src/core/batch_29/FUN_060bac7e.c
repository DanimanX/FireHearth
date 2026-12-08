/* ROM 0x060BAC7E */
// @func 0x060BAC7E DECOMPILED
#include "sh2.h"

/* Steps the small state machine that lives at obj+108 and returns its new
 * state word (obj+160).
 *
 * Evidence:
 *   r14 = obj+108, so the fields are: +12 -> 120 (`mov.l @(12,r14)`),
 *   +24 -> 132, +28 -> 136, +48 -> 156, +52 -> 160.
 *   `mov.l @(24,r14),r3` / `cmp/pl r3` returns 6 (`mov #6,r0` in the bra delay
 *   slot) when the +132 limit is not positive.
 *   `mov.l @(48,r14),r0` / `tst r0,r0`: zero returns the state word
 *   (`bra` to the epilogue with `mov.l @(52,r14),r0` in the delay slot).
 *   Otherwise the state word is dispatched at 0x060BACE0: 0 enters the start
 *   path (`bsr 0x060BADF0` = FUN_060badf0(obj), then +120 zero returns the
 *   state, else the state word is set to 5 and the body is shared), 5 enters
 *   the body directly, anything else just returns the state word.
 *   Body: `mov #-1,r6` / `mov.l @(12,r14),r5` / pool 0x060BAD48 = 0x060BAACC ->
 *   FUN_060baacc(obj, +120, -1), then +136 accumulates `*(u32 *)(+120)`
 *   (`mov.l @(12,r2),r3`, `add r3,r2`, `mov.l r2,@(28,r14)`), +120 is cleared
 *   and the state word becomes 6 when +136 has reached +132, else 0. */
extern void FUN_060badf0(u8 *obj);
extern void FUN_060baacc(u8 *obj, u32 a, u32 b);

u32 FUN_060bac7e(u8 *obj)
{
    u32 *st = (u32 *)(obj + 108);   /* st[3]=+120 st[6]=+132 st[7]=+136
                                       st[12]=+156 st[13]=+160 */

    if ((s32)st[6] <= 0)
        return 6;

    if (st[12] == 0)
        return st[13];

    if (st[13] != 0 && st[13] != 5)
        return st[13];

    if (st[13] == 0) {
        FUN_060badf0(obj);
        if (st[3] == 0)
            return st[13];
        st[13] = 5;
    }

    FUN_060baacc(obj, st[3], (u32)-1);
    st[7] += *(u32 *)st[3];
    st[3] = 0;
    st[13] = (st[7] >= st[6]) ? 6 : 0;

    return st[13];
}
