/* ROM 0x0601BB9E */
// @func 0x0601BB9E MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Keeps the word pair at +40/+44 consistent when one of them is negative:
 * if +44 (velocity) is negative, +40 (position/delta) takes its magnitude;
 * otherwise, if +40 is negative, +44 takes the magnitude of +40. Both tests
 * are `cmp/pz` (sign), and each branch stores the negated value in the delay
 * slot of the `bra` that skips the other case. */
void FUN_0601bb9e(u8 *o)
{
    s32 v = *(volatile s32 *)(o + 44);

    if (v < 0) {
        *(volatile s32 *)(o + 40) = -v;
    } else {
        s32 w = *(volatile s32 *)(o + 40);

        if (w < 0)
            *(volatile s32 *)(o + 44) = -w;
    }
}
