/* ROM 0x0600D14E */
// @func 0x0600D14E DECOMPILED
#include "sh2.h"

/* Direction bit-packer: builds a 4-bit index from the signs of the two
 * arguments and returns a *signed* byte from the 16-entry table at
 * 0x06058178 (High Work RAM; the table is not initialised by this routine).
 *   idx  = 1 if y < 0 else 2 if y > 0 else 0;    (`cmp/pz`/`cmp/pl` on r5)
 *   idx |= 8 if x < 0 else 4 if x > 0 else 0;    (same on r4)
 *   return (s8)table[idx & 15];                  (`mov #15` / `and`, then
 *                                                 `mov.b @(r0,r5),r0` in the
 *                                                 `rts` delay slot)
 * 1/2/4/8 are the four directions; the combination of both axes gives the
 * eight diagonals plus "no movement" (0). Ghidra's PTR_DAT name is misleading:
 * the pool entry 0x0600D1F4 holds the *address* of the table. */
#define G_TBL_06058178 (0x06058178)

s32 FUN_0600d14e(s32 x, s32 y)
{
    s32 idx = 0;

    if (y < 0)
        idx = 1;
    else if (y > 0)
        idx = 2;
    if (x < 0)
        idx |= 8;
    else if (x > 0)
        idx |= 4;
    return (s8)*(volatile s8 *)(G_TBL_06058178 + (idx & 15));
}
