/* ROM 0x0601D1E4 */
// @func 0x0601D1E4 DECOMPILED
#include "sh2.h"

/* Steps the 10-byte-record index `index` in the direction selected by `dir`
 * and returns the first index (0..2) whose record byte at +8 is zero, or -1
 * when FUN_0601d252 reports the table as blocked.
 *
 * Evidence:
 *   frame: `add #-4,r15` / `mov.l r5,@r15` keeps arg2, the `bsr 0x601D252`
 *   delay slot saves arg1 in r14.
 *   `tst r0,r0` / `bt` - a non-zero result returns `mov #-1,r0`.
 *   pool 0x0601D274 = 0x060BFC4A is the record base.
 *   `cmp/pl r3` (arg2 > 0) picks the incrementing loop; arg2 <= 0 takes the
 *   decrementing one.
 *   Incrementing: r6 = 3, r5 = 0, `add #1,r14`, `cmp/ge r6,r14` / `bf` wraps
 *   to 0 only when the new index is >= 3.
 *   Decrementing: r5 = 2, `add #-1,r14`, `cmp/pz r14` / `bt` wraps to r5 only
 *   when the new index went negative.
 *   The offset is `shll2` + `add` + `shll` (= *10) followed by `exts.b`, the
 *   probe is `mov.b @(8,r3)`, `tst` picks "found" (bt) versus "keep
 *   stepping" (bf back to the `add #1`/`add #-1`).
 *   r14 is returned in r0. */
extern u32 FUN_0601d252(u32 unused);

#define G_060BFC4A 0x060BFC4Au

s32 FUN_0601d1e4(s32 index, s32 dir)
{
    if (FUN_0601d252((u32)index) != 0)
        return -1;

    if (dir > 0) {
        for (;;) {
            index++;
            if (index >= 3)
                index = 0;
            if (*(u8 *)(G_060BFC4A + (s32)(s8)(u8)(index * 10) + 8) == 0)
                return index;
        }
    }

    for (;;) {
        index--;
        if (index < 0)
            index = 2;
        if (*(u8 *)(G_060BFC4A + (s32)(s8)(u8)(index * 10) + 8) == 0)
            return index;
    }
}
