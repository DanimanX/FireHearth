/* ROM 0x0602C920 */
// @func 0x0602C920 DECOMPILED
#include "sh2.h"

/* Clears the six 16-bit entries 1..6 of the VDP1 register block at
 * 0x25A00780, each time after handing the entry index to FUN_060b2f44.
 *
 * Evidence:
 *   r14 starts at 1 (`mov #1,r14`), r13 holds 0 (the value written), r10 = 7
 *   is the loop bound and r12 = FUN_060b2f44 (pool 0x0602CA8C), r11 =
 *   0x25A00780 (pool 0x0602CA88, an immediate, see `mov.w r13,@(r0,r11)`).
 *   The body is unrolled three times by the original compiler (`jsr` with
 *   `mov r14,r4` in the delay slot, then `shll r0` on the index and a 16-bit
 *   store at 0x25A00780 + index*2); `cmp/ge r10,r14` / `bf/s` re-enters at
 *   0x602C938 while the index is below 7. */
extern void FUN_060b2f44(u32 index);

#define G_25A00780 0x25A00780u

void FUN_0602c920(void)
{
    u32 i;

    for (i = 1; i < 7; i++) {
        FUN_060b2f44(i);
        sh2_wr16(G_25A00780 + i * 2u, 0);
    }
}
