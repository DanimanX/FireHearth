/* ROM 0x060315E0 */
// @func 0x060315E0 DECOMPILED
#include "sh2.h"

/* Maps an (a, b) code pair to a negative error code.
 *
 * The listing is two cmp/eq chains: a in {1,2,3,5,6,7,8} selects
 * -1,-2,-3,-5,-4,-10,-6; anything else falls through (the `bra` over the
 * second chain) to b in {1,2,3,4,5} which selects -7,-8,-9,-11,-10.  The
 * unknown-b path leaves r0 = b (r0 is loaded from r5 before the chain), so b
 * is returned unchanged.  Each cmp/eq compares the full 32-bit register
 * against a sign-extended immediate, and every case ends in `rts` with the
 * constant in the delay slot. */
s32 FUN_060315e0(s32 a, s32 b)
{
    switch (a) {
    case 1:  return -1;
    case 2:  return -2;
    case 3:  return -3;
    case 5:  return -5;
    case 6:  return -4;
    case 7:  return -10;
    case 8:  return -6;
    default: break;
    }

    switch (b) {
    case 1:  return -7;
    case 2:  return -8;
    case 3:  return -9;
    case 4:  return -11;
    case 5:  return -10;
    default: break;
    }

    return b;
}
