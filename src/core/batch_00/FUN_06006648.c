/* ROM 0x06006648 */
// @func 0x06006648 NON_MATCHING
#include "sh2.h"

extern void FUN_06006664(u32, u32);

/* Forwarder: r4 is passed through untouched and r5 is materialised as 0 in
 * the `bra` delay slot.
 *   ROM: a0 0c  (bra FUN_06006664, +0x1C) / e5 00 (mov #0,r5)
 * NON_MATCHING: the original reaches the callee with a 12-bit `bra`, which a
 * single-function translation unit cannot emit - FUN_06006664 is an external
 * symbol of unknown distance, so GCC produces
 * `mov.l .LC,r1 ; jmp @r1 ; mov #0,r5 ; nop` (8 bytes vs 4). Emitting `bra`
 * here is not expressible in C; gas rejects `bra <undefined symbol>` with
 * "relocation of undefined symbol overflows 12-bit field". No invented
 * encoding is used. */
void FUN_06006648(u32 a)
{
    FUN_06006664(a, 0);
}
