/* ROM 0x06027E9A */
// @func 0x06027E9A DECOMPILED
#include "sh2.h"

/* Scans 32 records (24 bytes apart, chained through +4) for the entry whose
 * first halfword matches the low half of arg1, then copies the 36-byte
 * counter block to the pointer passed as the fifth argument.
 *
 * Evidence:
 *   pool 0x06027F8C = 0x06068B1C (HIGH_WORK_RAM) is the array base and
 *   pool 0x06027F90 = 0x060BFBCC is the index source: `mov.w @r1,r2` then
 *   `muls.w r3,r2` with r3 = 52, MACL reloaded into r7, `exts.w r7,r7` and
 *   `mov.l @(r0,r7),r7` - i.e. `p = *(void **)(0x06068B1C + (s16)(52 * half))`.
 *   `tst r7,r7` / `bf` makes the walk a `while (p != 0)` loop with the head
 *   load in the `bra` delay slot.
 *   Each node: `mov.l @r7,r6` is the inner table, the walk advances the node
 *   by 24 (`add #24,r7`) and the inner entry by 22 (`add #22,r6`).
 *   Frame: 36 bytes (`add #-36,r15`), the outer counter is the halfword at
 *   sp+32 (`mov #32,r0`), the inner counter the halfword at sp+34
 *   (`mov #34,r0`); both are reset from r14 = 0 and incremented in place.
 *   The inner loop ends on the 0xFFFF terminator (`cmp/eq #-1,r0`), and the
 *   match test is `cmp/eq r3,r2` with r3 = `exts.w r4,r4`.
 *   On a match, or when p becomes 0, 9 words are copied from sp to
 *   `*(u32 *)(sp+44)` = the fifth (first stack) argument.
 *   Only the low half of arg1 is used, so arg1 is passed as a 32-bit word and
 *   truncated in the comparisons.  The remaining 32 bytes of the copied block
 *   are never written by this routine - the original copies whatever the
 *   frame happened to hold, so the local stays uninitialised here too. */
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)

void FUN_06027e9a(s32 target, u32 a2, u32 a3, u32 a4, u32 *out)
{
    u32 buf[9];                              /* 36-byte block at sp */
    u16 *outer = (u16 *)&buf[8];             /* sp+32 */
    u16 *inner = (u16 *)((u8 *)&buf[8] + 2); /* sp+34 */
    u8 *p;
    s32 i;

    *outer = 0;
    i = (s16)(52 * (s16)G_060BFBCC);
    p = *(u8 **)((u8 *)0x06068B1C + i);

    for (;;) {
        if (p == 0)
            break;
        {
            u8 *e = *(u8 **)p;

            *inner = 0;
            for (;;) {
                if (*(s16 *)e == -1)
                    break;
                if (*(s16 *)e == (s16)target)
                    goto done;
                e += 22;
                *inner = (u16)(*inner + 1);
            }
        }
        p += 24;
        *outer = (u16)(*outer + 1);
    }

done:
    for (i = 0; i < 9; i++)
        out[i] = buf[i];
}
