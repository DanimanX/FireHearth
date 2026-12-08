/* ROM 0x06014626 */
// @func 0x06014626 DECOMPILED
#include "sh2.h"

/* Copies four 16-bit words (8 bytes) from r5 to r4.  The last store is in the
 * rts delay slot.  Byte-swapped word copies like this are what the original
 * compiler emits for a struct of four u16 fields, so keep the word types. */
void FUN_06014626(u16 *dst, const u16 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
