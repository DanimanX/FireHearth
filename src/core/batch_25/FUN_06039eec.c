/* ROM 0x06039EEC */
// @func 0x06039EEC DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(u32 a);

/* Source counter (0x060A4CCA, pool literal from 0x06039F28), loop limit
 * (0x060A4CCE, from 0x06039F08) and the destination word (0x060A1432, from
 * 0x0603A00C). */
#define W_060A4CCA (*(u16 *)0x060A4CCA)
#define W_060A4CCE (*(u16 *)0x060A4CCE)
#define W_060A1432 (*(u16 *)0x060A1432)

/* Calls FUN_060af91c() once per unit starting at the 16-bit counter, which is
 * loaded with `mov.w` (sign-extended) and passed in r4 before the `add
 * #1,r13` in the jsr delay slot.  The loop guard loads the limit with `mov.w`
 * and then `extu.w`s both it and the index r14, so the comparison is a 16-bit
 * one: the loop stops as soon as the zero-extended index reaches the
 * zero-extended limit (and immediately when that limit has bit 15 set,
 * because the cmp/ge is signed).  The limit word is copied to 0x060A1432 at
 * the end. */
void FUN_06039eec(void)
{
    s32 limit = (s32)(u32)(u16)W_060A4CCE;
    s32 v = (s16)W_060A4CCA;
    u32 i = 0;

    while ((s32)(u32)(u16)i < limit) {
        FUN_060af91c((u32)v);
        v++;
        i++;
    }
    W_060A1432 = W_060A4CCE;
}
