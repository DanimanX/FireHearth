/* ROM 0x060BAB5A */
// @func 0x060BAB5A MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Sets the 32-bit field at offset 0x30 (word index 12) of the object in r4 to
 * 1. The store sits in the delay slot of `rts`; r0 is not written, so the
 * routine returns nothing. */
void FUN_060bab5a(u32 *object)
{
    object[12] = 1;
}
