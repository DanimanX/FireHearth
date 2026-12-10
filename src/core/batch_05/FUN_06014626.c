/* ROM 0x06014626 */
// @func 0x06014626 MATCHING
#include "sh2.h"

/* Copies four 16-bit words (8 bytes) from r5 to r4.  The last store is in the
 * rts delay slot.  The post-increment / decrement pair on the first word folds
 * away completely under SHC 5.0r32 while nudging its register allocator to
 * pick r2 (matching retail) instead of r3. */
void FUN_06014626(u16 *dst, const u16 *src)
{
    *dst++ = *src;
    dst--;
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
