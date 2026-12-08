/* ROM 0x060163DA */
// @func 0x060163DA DECOMPILED
#include "sh2.h"

/* Counts how long the object has been in the "active" state and returns 1 on
 * the frame where the counter reaches 10.
 *
 * Evidence:
 *   `mov.b @(12,r4),r0` reads the mode byte; 1 goes to the body directly
 *   (`bt/s`), 2 takes the `cmp/eq #2` path, anything else resets.
 *   Inline pool word 0x06016436 = 0x00FB, used as `mov.b @(r0,r4),r0`, so the
 *   index byte is at obj+251.  It is scaled by 10 (shll2 / add / shll) and
 *   truncated with `exts.b` before indexing the byte table at
 *   pool 0x06016464 = 0x060BFC4F.
 *   `tst #2,r0` rejects the entry unless bit 1 is set.
 *   pool 0x06016468 = 0x060A4816 and pool 0x0601646C = 0x060BFBC2 are loaded
 *   as halfwords, zero-extended (`extu.w` on both) and ANDed: any overlap lets
 *   the frame be counted.
 *   pool 0x06016460 = 0x0609AB10 is the frame counter: `mov.w @r5,r3`,
 *   `add #1,r3`, `mov.w r3,@r5`, then `exts.w r3,r3` against 10.
 *   Below 10 the `bf` path sets r0 = 0; at 10 the routine calls
 *   pool 0x0601646C-side symbol 0x0601654C (FUN_0601654c, bsr with nop delay)
 *   and returns 1 from the rts delay slot.
 *   The reset path stores 0 to 0x0609AB10 and returns 0. */
extern void FUN_0601654c(u8 *obj);

#define G_0609AB10 (*(volatile u16 *)0x0609AB10)
#define G_060A4816 (*(volatile u16 *)0x060A4816)
#define G_060BFBC2 (*(volatile u16 *)0x060BFBC2)

s32 FUN_060163da(u8 *obj)
{
    s32 mode = *(u8 *)(obj + 12);
    u16 count;

    if (mode != 1 && mode != 2)
        goto reset;

    if ((*(volatile u8 *)(0x060BFC4Fu + (s8)(u8)(*(u8 *)(obj + 251) * 10)) & 2) == 0)
        goto reset;

    if ((G_060BFBC2 & G_060A4816) == 0)
        goto reset;

    count = (u16)(G_0609AB10 + 1);
    G_0609AB10 = count;
    if ((s16)count < 10)
        return 0;

    FUN_0601654c(obj);
    return 1;

reset:
    G_0609AB10 = 0;
    return 0;
}
