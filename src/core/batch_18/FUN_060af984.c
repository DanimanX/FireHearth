/* ROM 0x060AF984 */
// @func 0x060AF984 DECOMPILED
#include "sh2.h"

/* Clears one halfword in each of the N records of the table at 0x060C3BE0 and
 * then either publishes or clears the pending pointer at 0x060C3C58.
 *
 *   0x060C3BE4  count (u32 word, re-read every iteration at 0x060AF99A)
 *   0x060C3BE0  table base (u32 word, also re-read every iteration)
 *   loop 0x060AF990: r6 = index, r5 = byte offset; the base plus the offset is
 *   written with a zero halfword (`mov.w r4,@r2`, r4 = 0), then index += 1 and
 *   offset += 10 (`add #10,r5`), i.e. 10-byte records.  The `bra` at
 *   0x060AF98C enters at the signed compare `cmp/ge r3,r6`.
 *   0x060C3C34 = halfword key, 0x060C3C30 = pointer, 0x060C3C58 = output slot
 *   (r6 = 0x060C3C1C, so +24 and +20; r5 = 0x060C3C58):
 *     if (halfword at 0x060C3C34 != 0)  -- `mov.w @(24,r6)` / `tst` / `bt`
 *         *(u32 *)0x060C3C58 = *(u32 *)(0x060C3C30);
 *         *(u32 *)*(u32 *)0x060C3C30 = 0;
 *         *(u16 *)(*(u32 *)0x060C3C58 + 4) = halfword at 0x060C3C34;
 *     else
 *         *(u32 *)0x060C3C58 = 0;
 * r0 is never set for the return value and no argument is read, so the
 * signature is (void). */
#define G_060C3BE0 (*(volatile u32 *)0x060C3BE0)
#define G_060C3BE4 (*(volatile u32 *)0x060C3BE4)
#define G_060C3C30 (*(volatile u32 *)0x060C3C30)
#define G_060C3C34 (*(volatile u16 *)0x060C3C34)
#define G_060C3C58 (*(volatile u32 *)0x060C3C58)

void FUN_060af984(void)
{
    s32 index;
    s32 offset;
    u32 rec;

    index = 0;                              /* mov #0,r4 / mov r4,r6 */
    offset = 0;                             /* bra delay: mov r4,r5  */

    while (index < (s32)G_060C3BE4) {       /* cmp/ge r3,r6 / bf */
        rec = G_060C3BE0;                   /* mov.l @r7,r2      */
        index = index + 1;                  /* add #1,r6         */
        rec = rec + (u32)offset;            /* add r5,r2         */
        offset = offset + 10;               /* add #10,r5        */
        *(volatile u16 *)rec = 0;           /* mov.w r4,@r2      */
    }

    if (G_060C3C34 != 0u) {                 /* mov.w @(24,r6) / tst / bt */
        rec = G_060C3C30;                   /* mov.l @(20,r6),r3 */
        G_060C3C58 = rec;                   /* mov.l r3,@r5      */
        *(volatile u32 *)rec = 0;           /* mov.l r4,@r2      */
        *(volatile u16 *)(G_060C3C58 + 4) = G_060C3C34;
    } else {
        G_060C3C58 = 0;                     /* mov.l r4,@r5      */
    }
}
