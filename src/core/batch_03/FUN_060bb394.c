/* ROM 0x060BB394 */
// @func 0x060BB394 MATCHING
#include "sh2.h"

/* Records three arguments into the object and clears the word at +8; that
 * clear is in the `rts` delay slot.
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed). */
void FUN_060bb394(u32 *p, u32 a, u32 b, u32 c)
{
    p[0] = a;
    p[1] = b;
    p[11] = c;
    p[2] = 0;
}
