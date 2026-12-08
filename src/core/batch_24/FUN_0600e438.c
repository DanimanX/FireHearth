/* ROM 0x0600E438 */
// @func 0x0600E438 DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(u32 v);

#define G_060A4836 (*(u16 *)0x060A4836)
#define G_060A4838 (*(u16 *)0x060A4838)

/* Releases the handles in [0x060A4836, 0x060A4836 + 0x060A4838).
 *
 * The pool literals 0x0600E494 = 0x060A4836 (base) and 0x0600E4B8 =
 * 0x060A4838 (count) are re-read on every iteration; the `bra` in the
 * prologue jumps straight to the comparison with r14 loaded in its delay slot,
 * and the body calls the pool literal 0x0600E4BC = 0x060AF91C with the current
 * handle before incrementing it (`add #1,r14` sits in the jsr delay slot).
 * Both operands are zero-extended with `extu.w`, so the bound is the full
 * 32-bit sum of the two halfwords. */
void FUN_0600e438(void)
{
    u32 i = G_060A4836;

    for (;;) {
        u32 limit = (u32)G_060A4836 + (u32)G_060A4838;

        if ((u32)(u16)i >= limit)
            break;
        FUN_060af91c(i);
        i++;
    }
}
