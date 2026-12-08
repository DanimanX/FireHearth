/* ROM 0x06055F68 */
// @func 0x06055F68 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Absolute value. `cmp/pl r4` is the signed "r4 > 0" test: the positive arm
 * returns r4 unchanged (`mov r4,r0` is the delay slot of the first `rts`), and
 * everything else (<= 0) falls through to `neg r4,r0`. Zero therefore takes the
 * negate path, which is harmless, and 0x80000000 negates to itself, so this is
 * plain |x| for every input. */
s32 FUN_06055f68(s32 value)
{
    if (value > 0) {
        return value;
    }
    return -value;
}
