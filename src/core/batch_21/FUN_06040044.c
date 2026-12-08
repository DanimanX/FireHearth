/* ROM 0x06040044 */
// @func 0x06040044 DECOMPILED
#include "sh2.h"

/* Teardown of the record at r4: runs the two setup/release hooks, and while
 * the record's first byte is below 2 it drains ten counter values.
 *
 *   bsr 0x0603F720 (delay `mov r4,r13`)   -> setup on the record
 *   pool 0x0604027C = 0x06040FB4          -> per-frame hook, no arguments
 *   mov #2,r3 / mov.b @r13,r4 / cmp/ge r3,r4
 *       -> `mov.b` sign extends, so only (s8) rec[0] < 2 enters the block
 *   cmp/eq #1,r0 -> pool 0x06040280 = 0x0602C84C called with
 *       r4 = 0, r5 = 1, r6 = 1 (`mov #0,r4` is the jsr delay slot)
 *   loop (r14 = 10 down to 0):
 *       bsr 0x0603F664 with r4 = rec+4 (delay `add #4,r4`), r5 = r14, r6 = 10
 *       jsr @r12, r12 = pool 0x06040284 = 0x06005B24 (no arguments)
 *       -- then r14-1, the same pair again with the new r14, and r14-1;
 *       `exts.w r14,r3 / cmp/pl r3 / bt 0x06040072` repeats while r14 > 0.
 *       So the call order is 10,9,8,7,6,5,4,3,2,1 and the loop ends with
 *       r14 == 0.
 *   bsr 0x0604010A (delay `mov r13,r4`)
 *   pool 0x06040288 = 0x060A694C : `mov #-1,r2 / mov.b r2,@r13` sets rec[0]
 *       to -1, then `mov.w @r4,r3 / add #-1,r3 / mov.w r3,@r4` decrements the
 *       word counter. r0 is unused. */
extern void FUN_0603f720(u8 *rec);
extern void FUN_06040fb4(void);
extern void FUN_0602c84c(u32 a1, u32 a2, u32 a3);
extern void FUN_0603f664(u32 a1, u32 a2, u32 a3);
extern void FUN_06005b24(void);
extern void FUN_0604010a(u8 *rec);

#define G_060A694C (*(u16 *)0x060A694C)

void FUN_06040044(u8 *rec)
{
    s32 i;

    FUN_0603f720(rec);
    FUN_06040fb4();
    if ((s8)rec[0] < 2) {
        if ((s8)rec[0] == 1)
            FUN_0602c84c(0, 1, 1);
        i = 10;
        do {
            FUN_0603f664((u32)(rec + 4), (u32)i, 10);
            FUN_06005b24();
            i = i - 1;
            FUN_0603f664((u32)(rec + 4), (u32)i, 10);
            FUN_06005b24();
            i = i - 1;
        } while (i > 0);
    }
    FUN_0604010a(rec);
    rec[0] = 0xFF;
    G_060A694C = G_060A694C - 1;
}
