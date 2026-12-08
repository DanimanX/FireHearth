/* ROM 0x06040200 */
// @func 0x06040200 DECOMPILED
#include "sh2.h"

/* Zeroes the half-word at p+0x14 and the flag byte at 0x0607A87D. The byte
 * store sits in the `rts` delay slot, so it always executes. */
void FUN_06040200(u16 *p)
{
    p[10] = 0;                      /* p + 0x14 */
    *(volatile u8 *)0x0607A87D = 0;
}
