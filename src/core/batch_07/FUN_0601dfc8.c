/* ROM 0x0601DFC8 */
// @func 0x0601DFC8 DECOMPILED
#include "sh2.h"

/* Biases both coordinate arguments by the 32-bit work-RAM bases at
 * 0x060A1458/0x060A145C and forwards straight to FUN_0601dfb4 as a tail call
 * (`add #8,r15` in the `bra` delay slot). The two word arguments are spilled
 * to the frame because each base is loaded separately after the other
 * argument has been evaluated; r6/r7 are never touched, so arguments 3 and 4
 * are pure pass-through. */
extern void FUN_0601dfb4(u32 a0, u32 a1, u32 a2, u32 a3);

#define G_060A1458 (*(volatile u32 *)0x060A1458)
#define G_060A145C (*(volatile u32 *)0x060A145C)

void FUN_0601dfc8(u32 a0, u32 a1, u32 a2, u32 a3)
{
    FUN_0601dfb4(G_060A1458 + a0, G_060A145C + a1, a2, a3);
}
