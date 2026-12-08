/* ROM 0x06039EA4 */
// @func 0x06039EA4 DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(u32 v);

#define G_060A4CC8 (*(u16 *)0x060A4CC8)
#define G_060A4CCC (*(u16 *)0x060A4CCC)
#define G_060A4CCE (*(u16 *)0x060A4CCE)
#define G_060A1432 (*(u16 *)0x060A1432)

/* Same release loop as FUN_0600e438 but sourced from 0x060A4CC8:
 *
 *   id = (s16)G_060A4CC8;                 (`mov.w` sign-extends, no extu)
 *   for (i = 0; i < G_060A4CCC + G_060A4CCE; i++) {
 *       FUN_060af91c(id);  id++;  i++;
 *   }                                     (pool 0x06039F24 = 0x060AF91C)
 *   G_060A1432 = G_060A4CC8;              (pool 0x06039F0C)
 *
 * Base 0x060A4CC8, count 0x060A4CCC and limit byte 0x060A4CCE are the pool
 * literals 0x06039F1C, 0x06039F20 and 0x06039F08; the `bra` in the prologue
 * jumps to the comparison with `mov #0,r14` in its delay slot.  Both operands
 * are `extu.w`-ed, so the bound is the 32-bit sum of the halfwords. */
void FUN_06039ea4(void)
{
    s32 id = (s16)G_060A4CC8;
    u32 i = 0;

    for (;;) {
        u32 limit = (u32)G_060A4CCC + (u32)G_060A4CCE;

        if ((u32)(u16)i >= limit)
            break;
        FUN_060af91c((u32)id);
        id++;
        i++;
    }

    G_060A1432 = G_060A4CC8;
}
