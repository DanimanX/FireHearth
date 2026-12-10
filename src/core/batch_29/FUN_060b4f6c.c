/* ROM 0x060B4F6C */
// @func 0x060B4F6C DECOMPILED
#include "sh2.h"

/* Reports the state word of an animation object into two caller cells.
 *
 * Evidence:
 *   r4 = the object, r5 and r6 are two output pointers (r5 is also reused as a
 *   zero argument later, r6 is parked in r13).  A null object takes the error
 *   path: `bsr 0x060B553A` (FUN_060b553a) with r4 = -11 in the delay slot.
 *   `mov.l @(4,r14),r3` / `mov.l r3,@r5` copies obj+4 into the first output
 *   before anything else.
 *   pool 0x060B4FD0 = 0x060BAA6A is only used later; the loader call is
 *   `bsr 0x060B4B4C` (gfs_get_file_info) with r4 = obj, r5 = r6 = 0 and one word
 *   pushed (`mov.l r2,@-r15` where r2 = the frame address), i.e. a fifth
 *   argument pointing at the frame word the callee fills in.  That word is
 *   read with `mov.l @r15,r0` after `add #4,r15` and tested with `tst #64`.
 *   When bit 6 is set the second output is cleared and the routine jumps
 *   straight to the exit (`bra 0x060B4FC2`).
 *   Otherwise `mov.l @(4,r14),r0` / `cmp/eq #2`: for a state-2 object the
 *   second output takes the pool 0x060B4FD0 = 0x060BAA6A ->
 *   FUN_060baa6a(obj) result (stored in the `bra` delay slot), else it takes
 *   `*(u32 *)((obj+108)+8)` - the frame word at sp+4 holds obj+108
 *   (`add #108,r2`) and is reloaded with `mov.l @(4,r15),r2`.
 *   Every path ends in `bsr 0x060B553A` with r4 = 0, including the null-object
 *   path (which therefore calls it twice: -11 and then 0). */
extern void FUN_060b553a(s32 code);
extern void gfs_get_file_info(u8 *obj, u32 a, u32 b, u32 c, u32 *out);
extern u32 FUN_060baa6a(u8 *obj);

void FUN_060b4f6c(u8 *obj, u32 *out_a, u32 *out_b)
{
    u32 flags;

    if (obj == 0) {
        FUN_060b553a(-11);
        goto done;
    }

    *out_a = *(u32 *)(obj + 4);

    gfs_get_file_info(obj, 0, 0, 0, &flags);

    if (flags & 64) {
        *out_b = 0;
        goto done;
    }

    if (*(u32 *)(obj + 4) == 2)
        *out_b = FUN_060baa6a(obj);
    else
        *out_b = *(u32 *)(obj + 116);   /* ((u8 *)obj + 108) + 8 */

done:
    FUN_060b553a(0);
}
