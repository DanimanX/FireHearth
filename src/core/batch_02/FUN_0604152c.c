/* ROM 0x0604152C */
// @func 0x0604152C DECOMPILED
#include "sh2.h"

extern void FUN_0604154e(void);

/* Publishes the LOW_WORK_RAM address 0x00263800 into the High Work RAM cell
 * 0x060A4904 and then tail-calls FUN_0604154e. In the original the store runs
 * in the delay slot of a `bra` straight to FUN_0604154e's entry.
 *
 * Difference from the original (kept deliberately): GCC reaches the external
 * callee through a literal-pool slot (`mov.l pool,r1 / jmp @r1`) and also
 * needs pool slots for the cell address and the constant; that is three pool
 * words plus five code instructions against the original's four instructions
 * and a direct `bra`. Semantics are the same: the cell is written before
 * control reaches FUN_0604154e. */
#define G_060A4904 (*(u32 *)0x060A4904)
#define LOW_RAM_00263800 0x00263800u

void FUN_0604152c(void)
{
    G_060A4904 = LOW_RAM_00263800;
    FUN_0604154e();
}
