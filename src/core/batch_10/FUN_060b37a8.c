/* ROM 0x060B37A8 */
// @func 0x060B37A8 DECOMPILED
#include "sh2.h"

#define G_060C46AC (*(volatile u32 *)0x060C46AC)   /* word-table base pointer */

/* Splits the 16-bit record `idx` of the table pointed to by 0x060C46AC into
 * two fields of the output object: the high byte as a halfword at +0, the low
 * byte as a byte at +2 (`extu.b` before the store, so no sign extension).
 * Both fields are loaded separately (`mov.w @r3,r2` then `mov.w @r7,r3`): the
 * store through `out` may alias the table, so the pointer cell and the word
 * are re-read. */
void FUN_060b37a8(u8 *out, u8 idx)
{
    *(volatile u16 *)out = ((const volatile u16 *)G_060C46AC)[idx] & 0xFF00u;
    *(volatile u8 *)(out + 2) = (u8)((const volatile u16 *)G_060C46AC)[idx];
}
