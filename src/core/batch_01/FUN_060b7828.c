/* ROM 0x060B7828 */
// @func 0x060B7828 DECOMPILED
#include "sh2.h"

/* Writes the low half of r4 to the 16-bit cell at 0x25890008 with
 * `mov.w r4,@r3` in the delay slot of `rts` (so it always executes). Only
 * r4[0:15] is used; the reader is FUN_060b780e. The location is the
 * cache-through alias of 0x05890008; its hardware meaning is unconfirmed. */
#define G_25890008 (*(volatile u16 *)0x25890008)

void FUN_060b7828(u16 value)
{
    G_25890008 = value;
}
