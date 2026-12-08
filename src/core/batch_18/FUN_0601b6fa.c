/* ROM 0x0601B6FA */
// @func 0x0601B6FA DECOMPILED
#include "sh2.h"

extern u32 FUN_0600b344(void *p);
extern void FUN_0601b7c2(void *p);

/* Sweeps the ring of objects rooted at 0x060A1368 and lets the peer callback
 * clean up every live object that is not already idle.
 *
 *   0x060A48F2  guard byte: a non-zero value returns at once (`mov.b @r3,r1`
 *               / `tst` / `bf`).
 *   r14 = *(*0x060A1368 + 4)  -- the head slot plus one ring step, the second
 *                                load sitting in the `bra` delay slot.
 *   Ring end test at 0x0601B73A: index = byte at entry+15, r0 = 0x060A1368 +
 *   (s8)(index * 20) (`shll2`/`add`/`shll2` then `exts.b`), and the walk stops
 *   when *4(r0) == entry.
 * Per entry: FUN_0600b344(entry + 20) must be non-zero; then the halfword at
 * entry+92 (0x5C) is skipped when it is 0, 2 or 4 (three `cmp/eq` in a row),
 * and otherwise FUN_0601b7c2(entry + 20) runs (bsr with `add #20,r4` in the
 * delay slot).  The step `mov.l @(4,r14),r14` then closes the iteration.
 * No argument is read and r0 is never set, so the signature is (void). */
#define G_060A48F2 (*(volatile u8 *)0x060A48F2)
#define ENTRY_OF(i) (0x060A1368u + (u32)(s32)(s8)((i) * 20))

void FUN_0601b6fa(void)
{
    u32 entry;

    if (G_060A48F2 != 0u)
        return;

    entry = *(u32 *)(0x060A1368u + 4);          /* mov.l @(4,r13),r14 */
    entry = *(u32 *)(entry + 4);                /* bra delay slot     */

    while (entry != *(u32 *)(ENTRY_OF(*(u8 *)(entry + 15)) + 4)) {
        if (FUN_0600b344((void *)(entry + 20)) != 0u) {
            u16 state = *(u16 *)(entry + 92);

            if (state != 0u && state != 2u && state != 4u)
                FUN_0601b7c2((void *)(entry + 20));
        }
        entry = *(u32 *)(entry + 4);            /* mov.l @(4,r14),r14 */
    }
}
