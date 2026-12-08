/* ROM 0x06014638 */
// @func 0x06014638 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Adds the four 16-bit components of `src` to those of `dst`, in place.
 * Fully unrolled in the ROM (offsets 0, 2, 4, 6); the last add leaves its
 * result in the rts delay slot. */
void FUN_06014638(volatile u16 *dst, const volatile u16 *src)
{
    dst[0] += src[0];
    dst[1] += src[1];
    dst[2] += src[2];
    dst[3] += src[3];
}
