/* ROM 0x06005410 */
// @func 0x06005410 DECOMPILED
#include "sh2.h"

/* Clears the 32-bit word pointed to by r4.
 *   ROM: e3 00 (mov #0,r3) / 00 0b (rts) / 24 32 (mov.l r3,@r4)
 * The store is executed in the `rts` delay slot. r4 is only read, so it is
 * the single pointer argument; r0 is never written, so the function is void. */
void FUN_06005410(u32 *p)
{
    *p = 0;
}
