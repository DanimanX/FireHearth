/* ROM 0x0601BBFE */
// @func 0x0601BBFE MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Mirror of FUN_0601bb9e for the positive side, using `cmp/pl` (strictly
 * greater than zero): if +44 is positive, +40 takes its negation; otherwise,
 * if +40 is positive, +44 takes the negation of +40. A zero in +44 therefore
 * never triggers the first branch (unlike FUN_0601bb9e, where the sign test
 * does catch zero). */
void FUN_0601bbfe(u8 *o)
{
    s32 v = *(volatile s32 *)(o + 44);

    if (v > 0) {
        *(volatile s32 *)(o + 40) = -v;
    } else {
        s32 w = *(volatile s32 *)(o + 40);

        if (w > 0)
            *(volatile s32 *)(o + 44) = -w;
    }
}
