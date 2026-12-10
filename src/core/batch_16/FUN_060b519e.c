/* ROM 0x060B519E */
// @func 0x060B519E DECOMPILED
#include "sh2.h"

extern u32 FUN_060b553a(s32);
extern void gfs_get_file_info(u8 *, u32, u32, u32 *);

/* Swaps the dword at +104 of the object for the new value.
 *   The routine carries no literal pool at all: FUN_060b553a, gfs_get_file_info and
 *   the two constants -11/-17 are reached with direct `bsr`/`bra`/`mov`
 *   encodings (the words at 0x060B51B8 are data, unreachable).
 *   r14 = r4 (the object), r5 (the new value) is spilled to the frame at +4.
 *     null object      -> `bsr FUN_060b553a` with `mov #-11,r4` in the delay
 *                         slot, and the callee's r0 is returned.
 *     otherwise        -> `mov.l r2,@-r15` pushes r15 as the fourth argument,
 *                         `mov #0,r7` fills r5 and r6, then gfs_get_file_info
 *                         runs; the pushed slot is read back with
 *                         `mov.l @r15,r0` and `tst #64` tests bit 6.
 *     bit 6 set        -> `mov #-17,r0`, returned.
 *     bit 6 clear      -> r4 = r14 + 12, `mov.l @(92,r4),r3` saves the dword at
 *                         object+104 in the frame at +8, the frame's new value
 *                         is written back to object+104, FUN_060b553a(0) runs
 *                         and the saved dword is returned in r0.
 * The only constants here are the offsets 104 (= 12 + 92), 64 and the -11/-17
 * codes. */
u32 FUN_060b519e(u8 *obj, u32 value)
{
    u32 out;
    u32 old;

    if (obj == 0)
        return FUN_060b553a(-11);

    gfs_get_file_info(obj, 0, 0, &out);
    if ((out & 64) != 0)
        return (u32)-17;

    old = *(u32 *)(obj + 104);
    *(u32 *)(obj + 104) = value;
    FUN_060b553a(0);
    return old;
}
