/* ROM 0x0601D746 */
// @func 0x0601D746 DECOMPILED
#include "sh2.h"

/* Pointer cell that receives the LOW_WORK_RAM address 0x00263800.
 *
 * Difference from the original (kept deliberately): the 1995 compiler kept
 * both operands -- the cell address and the 0x00263800 constant -- in one
 * shared literal block outside the function's own 8 bytes, so the routine is
 * `mov.l pool1,r3 / mov.l pool2,r1 / rts / mov.l r3,@r1`. GCC places a
 * two-word pool at the end of the function, which is inside the symbol size,
 * so the emitted stream is 8 instructions against the original 4. The store
 * itself is identical. */
#define G_0609AC5C (*(u32 *)0x0609AC5C)
#define LOW_RAM_00263800 0x00263800u

void FUN_0601d746(void)
{
    G_0609AC5C = LOW_RAM_00263800;
}
