/* ROM 0x060495A0 */
// @func 0x060495A0 DECOMPILED
#include "sh2.h"

extern s16 FUN_060b1bc4(u32 v);

/* Range check: both relative offsets of a record must fall inside
 * [-128, 128].
 *
 *   0x060A481C  table of record pointers; the head is read twice
 *               (`mov.l @r3,r2` at 0x060495AA and again at 0x060495BE),
 *               with the fields +28 and +32 as the reference position.
 *   offsets:    (s16)FUN_060b1bc4(*(u32 *)(p + 8)  - *(u32 *)(head + 28))
 *               (s16)FUN_060b1bc4(*(u32 *)(p + 12) - *(u32 *)(head + 32))
 *               -- `sub r3,r4` in the `jsr` delay slot, and FUN_060b1bc4 is
 *               `shlr16` + `exts.w`, i.e. the signed high half of the
 *               difference.  Each result is stored as a halfword at sp+8 /
 *               passed in r5 and re-read with `mov.w`, so the sign extension
 *               is explicit twice.
 *   limits:     -128 (`mov #-128,r6`) and the pool halfword at 0x06049668,
 *               whose value is 0x0080 = 128 (`mov.w`, sign-extended).
 * Both comparisons are signed: `cmp/ge r6,r4` for the lower bound and
 * `cmp/gt r7,r4` for the upper one, each followed by an early return 0; the
 * success path loads r0 = 1 at 0x06049604.  Hence s32 result, one pointer
 * argument. */
#define G_060A481C (*(volatile u32 *)0x060A481C)

s32 FUN_060495a0(u32 p)
{
    u32 head;
    s16 lo;
    s16 hi;

    head = G_060A481C;                      /* mov.l @r3,r2 */
    lo = FUN_060b1bc4(*(u32 *)(p + 8) - *(u32 *)(head + 28));
    head = G_060A481C;                      /* mov.l @r3,r2 again */
    hi = FUN_060b1bc4(*(u32 *)(p + 12) - *(u32 *)(head + 32));

    if (lo < -128 || lo > 128)              /* cmp/ge r6,r4 / cmp/gt r7,r4 */
        return 0;                           /* mov #0,r0 */
    if (hi < -128 || hi > 128)              /* exts.w r5,r4 / same pair */
        return 0;
    return 1;                               /* mov #1,r0 */
}
