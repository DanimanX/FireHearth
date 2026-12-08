/* ROM 0x06007F60 */
// @func 0x06007F60 NON_MATCHING
#include "sh2.h"

extern void FUN_06007f6c(u32, u32);

/* Forwarder with a constant second argument.
 *   ROM: a0 04 (bra FUN_06007f6c, +0x08) / e5 01 (mov #1,r5)
 * NON_MATCHING: the original tail call is a 12-bit `bra`; an external callee
 * of unknown distance forces GCC to `mov.l .LC,r1 ; jmp @r1 ; mov #1,r5 ;
 * nop` (8 bytes vs 4). See FUN_06006648.c for the same limitation. */
void FUN_06007f60(u32 a)
{
    FUN_06007f6c(a, 1);
}
