/* ROM 0x06042E04 */
// @func 0x06042E04 MATCHING
#include "sh2.h"

/* Deliberate spin trap: `bra 0x06042E04` (af fe, -2) / `nop` (00 09), i.e. a
 * branch onto its own address. The nop at 0x06042E06 is the branch delay
 * slot, so the routine can never return; it reads no argument and writes no
 * register.
 * Context: second of two identical 4-byte traps that follow the literal pool
 * ending at 0x06042DFF; the next routine's prologue starts at 0x06042E08.
 * Whether these are real `for(;;)` handlers or padding that happens to decode
 * this way cannot be settled statically; they are written as endless loops
 * because that reproduces the bytes exactly. */
void FUN_06042e04(void)
{
    for (;;)
        ;
}
