/* ROM 0x06042E00 */
// @func 0x06042E00 MATCHING
#include "sh2.h"

/* Deliberate spin trap: `bra 0x06042E00` (af fe, -2) / `nop` (00 09), i.e. a
 * branch onto its own address. The nop at 0x06042E02 is the branch delay
 * slot, so the routine can never return; it reads no argument and writes no
 * register.
 * Context: it sits in the gap after the literal pool that ends at 0x06042DFF
 * (FUN_06042c36 ends at 0x06042D60) and before the prologue at 0x06042E08.
 * Whether these two identical 4-byte traps are real `for(;;)` handlers or
 * padding that happens to decode this way cannot be settled statically; they
 * are written as endless loops because that reproduces the bytes exactly.
 * FUN_06042e04 is the second, identical trap. */
void FUN_06042e00(void)
{
    for (;;)
        ;
}
