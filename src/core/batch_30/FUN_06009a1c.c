/* ROM 0x06009A1C */
// @func 0x06009A1C DECOMPILED
#include "sh2.h"

/* Two-flag guard around two probes of `p`.
 *   pool 0x06009AA4 = 0x060BFBB8 (byte) and 0x06009AA8 = 0x060BFBB9 (byte):
 *   both must be non-zero for the `jsr @r3` to FUN_0600AC00, whose argument
 *   is set in the delay slot (`mov r14,r4`).
 *   Then two `bsr` calls on the same pointer: FUN_06009A6A (result kept in
 *   the frame slot) and FUN_06009D4E.
 *   0x06009A44 `tst r1,r1; bf 0x6009A54` and `tst r4,r4; bf 0x6009A54`:
 *   the flag is 1 if either result is non-zero, 0 if both are zero.
 *   0x06009A5C `mov.w 0x6009A96,r0` = 0x0092 (word literal), used as
 *   `mov.b r3,@(r0,r14)` to clear byte p+0x92 when the flag is 0.
 * Returns r5 (0 or 1) via `mov r5,r0`. */
#define G_060BFBB8 (*(u8 *)0x060BFBB8)
#define G_060BFBB9 (*(u8 *)0x060BFBB9)

extern void FUN_0600ac00(u32 p);
extern u32 FUN_06009a6a(u32 p);
extern u32 FUN_06009d4e(u32 p);

u32 FUN_06009a1c(u32 p)
{
    u32 a, b;

    if (G_060BFBB8 != 0 && G_060BFBB9 != 0)
        FUN_0600ac00(p);
    a = FUN_06009a6a(p);
    b = FUN_06009d4e(p);
    if (a == 0 && b == 0) {
        *(u8 *)(p + 0x0092) = 0;
        return 0;
    }
    return 1;
}
