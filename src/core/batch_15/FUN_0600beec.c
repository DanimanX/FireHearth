/* ROM 0x0600BEEC */
// @func 0x0600BEEC DECOMPILED
#include "sh2.h"

/* Range test over four 2x16-bit pairs (8 halfwords, r4 += 4 per iteration):
 *   for (i = 0; i < 4; i++, e += 2)
 *       if (e[0] > 0 && e[0] < 0x0140 && e[1] > 0 && e[1] < 0x00E0)
 *           return 1;
 *   return 0;
 * `cmp/pl` is the lower bound (>0), `cmp/ge` with the pool words
 * 0x0600C004 = 0x0140 and 0x0600C006 = 0x00E0 the exclusive upper bounds.
 * Both cell bounds and the caller's meaning are unconfirmed; FUN_0600be9c in
 * this batch tests the same two words as 0x0140/0x00E0. */
s32 FUN_0600beec(s16 *e)
{
    s32 i;

    for (i = 0; i < 4; i++, e += 2) {
        if (e[0] > 0 && e[0] < 0x0140 && e[1] > 0 && e[1] < 0x00e0)
            return 1;
    }
    return 0;
}
