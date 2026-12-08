/* ROM 0x06007F5C */
// @func 0x06007F5C NON_MATCHING
#include "sh2.h"

extern void FUN_06007f6c(u32, u32);

/* Forwarder with a constant second argument.
 *   ROM: a0 06 (bra FUN_06007f6c, +0x0C) / e5 00 (mov #0,r5)
 * NON_MATCHING: the original tail call is a 12-bit `bra`; an external callee
 * of unknown distance forces GCC to `mov.l .LC,r1 ; jmp @r1 ; mov #0,r5 ;
 * nop` (8 bytes vs 4). See FUN_06006648.c for the same limitation. */
void FUN_06007f5c(u32 a)
{
    FUN_06007f6c(a, 0);
}
