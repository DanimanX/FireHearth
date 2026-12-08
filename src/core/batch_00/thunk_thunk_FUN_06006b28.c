/* ROM 0x06006BE2 */
// @func 0x06006BE2 NON_MATCHING
#include "sh2.h"

extern void FUN_06006b28(u32);

/* Pure forwarder: r4 is passed through untouched, nothing else is written.
 *   ROM: af a1 (bra FUN_06006b28, -0xBE) / 00 09 (nop)
 * NON_MATCHING: the original tail call is a 12-bit `bra`; an external callee
 * of unknown distance forces GCC to `mov.l .LC,r1 ; jmp @r1` (6 bytes vs 4).
 * See FUN_06006648.c for the same limitation. */
void thunk_thunk_FUN_06006b28(u32 a)
{
    FUN_06006b28(a);
}
