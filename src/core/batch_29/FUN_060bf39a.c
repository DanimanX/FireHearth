/* ROM 0x060BF39A */
// @func 0x060BF39A DECOMPILED
#include "sh2.h"

/* Bumps the +180 counter of every active slot-4 object whose +28 flags overlap
 * the argument mask, then notifies the object.
 *
 * Evidence:
 *   pool 0x060BF404 = 0x060C56FC (HIGH_WORK_RAM) is added to the per-object
 *   byte index, pool 0x060BF408 = 0x060B8BAE is the slot accessor and
 *   pool 0x060BF40C = 0x060B99D4 the notifier; r10 = arg1.
 *   The loop runs r14 = 0..31 (`mov #32,r3` / `cmp/hs r3,r14`), the index is
 *   passed in r4 (`mov r14,r4` in the jsr delay slot).
 *   `tst r4,r4` skips empty slots.  The slot accessor returns a pointer to the
 *   object pointer, so `mov.l @r4,r5` loads the object into r5 and r6 = r5.
 *   `add #52,r5` / `mov.l @(4,r5),r0` reads obj+56; only the value 4
 *   continues.
 *   The mask test is `mov.l @(28,r6),r2` + base, `mov.b @r2,r3`, `extu.b` on
 *   both sides, `and`, `tst`; `bt` skips the update.
 *   Inline pool word 0x060BF402 = 0x0080 is the offset added to r5 (already
 *   obj+52), so the counter is obj+52+0x80 = obj+180: incremented and stored
 *   in the jsr delay slot (`mov.l r3,@(r0,r5)`).
 *   The notifier is called with r4 = the slot pointer and r5 = obj+52. */
extern u8 *FUN_060b8bae(u32 index);
extern void FUN_060b99d4(u32 *slot, u8 *obj52);

void FUN_060bf39a(u32 mask)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        u32 *slot = (u32 *)FUN_060b8bae(i);
        u8 *obj;

        if (slot == 0)
            continue;

        obj = (u8 *)*slot;
        if (*(u32 *)(obj + 56) != 4)
            continue;

        if (((*(u8 *)(*(u32 *)(obj + 28) + 0x060C56FC)) & (u8)mask) == 0)
            continue;

        *(u32 *)(obj + 180) += 1;
        FUN_060b99d4(slot, obj + 52);
    }
}
