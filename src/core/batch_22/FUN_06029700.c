/* ROM 0x06029700 */
// @func 0x06029700 DECOMPILED
#include "sh2.h"

/* Initialises the record at 0x060A14D0 and registers channels 0..4.
 *
 * Evidence:
 *   pool 0x060298A0 = 0x060A14D0 is loaded into r4 for the first call and into
 *   r5 for the second; pool 0x060298A4 = 0x060AAD90 (called with r4 =
 *   0x060A14D0) and pool 0x060298A8 = 0x060AADB4 (called with r4 = r5).
 *   `mov #1,r0` / `mov.b r0,@(8,r5)` / `mov.b r0,@(9,r5)` set bytes 8 and 9 to
 *   1 between the two calls.
 *   Four `bsr 0x6029738` calls take (r4, r5) = (0,0), (1,0), (2,0), (3,0):
 *   `mov #0,r5` precedes each and the index arrives in the bsr delay slot.
 *   The last one is a real tail call: `mov #4,r4` / `mov #0,r5` / `bra
 *   0x6029738` with `lds.l @r15+,pr` in the delay slot restores our caller's
 *   return address first. */
extern void FUN_060aad90(u32 p);
extern void FUN_060aadb4(u32 p);
extern void FUN_06029738(u32 index, u32 flags);

#define G_060A14D0 0x060A14D0u

void FUN_06029700(void)
{
    FUN_060aad90(G_060A14D0);
    *(u8 *)(G_060A14D0 + 8) = 1;
    *(u8 *)(G_060A14D0 + 9) = 1;
    FUN_060aadb4(G_060A14D0);

    FUN_06029738(0, 0);
    FUN_06029738(1, 0);
    FUN_06029738(2, 0);
    FUN_06029738(3, 0);
    FUN_06029738(4, 0);
}
