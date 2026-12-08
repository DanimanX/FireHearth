/* ROM 0x060B7A5A */
// @func 0x060B7A5A NON_MATCHING
#include "sh2.h"

extern void FUN_060b7a70(u32, u32, u32, u32);

/* Forwarder: r4, r5 and r6 are passed through untouched and r7 is
 * materialised as 0 in the `bra` delay slot.
 *   ROM: a0 09 (bra FUN_060b7a70, +0x12) / e7 00 (mov #0,r7)
 * NON_MATCHING: the original tail call is a 12-bit `bra`; an external callee
 * of unknown distance forces GCC to `mov.l .LC,r1 ; jmp @r1 ; mov #0,r7 ;
 * nop` (8 bytes vs 4). See FUN_06006648.c for the same limitation. */
void FUN_060b7a5a(u32 a, u32 b, u32 c)
{
    FUN_060b7a70(a, b, c, 0);
}
