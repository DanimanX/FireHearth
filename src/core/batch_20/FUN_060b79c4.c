/* ROM 0x060B79C4 */
// @func 0x060B79C4 DECOMPILED
#include "sh2.h"

/* Polls the halfword at 0x25890008 (an A-bus address, outside the regions
 * this repo names) until one of the bits selected by the mask shows up.
 *
 *   r11 = 0x25890008, r13 = 0x00240000, r14 = 0, r1 = -3;
 *   do {
 *       v  = *(u16 *)r11;               (`mov.w @r11,r6`)
 *       r3 = (u16)v & (u16)mask;        (`extu.w` both, `and r2,r3`)
 *       if (r3 != 0) { *out = v; return 0; }
 *                                       (`mov.w r6,@r5` in the `bra` delay
 *                                        slot, r1 = r14 = 0, `mov r1,r0`)
 *       i += 1;                         (r7)
 *   } while (i < 0x00240000);           (`cmp/ge r13,r7`, signed against
 *                                        0x00240000)
 *   return -3;                          (r1 keeps its initial `mov #-3,r1`)
 *
 * Both the mask and the sampled word are narrowed to halfwords before the
 * `and`; the value written back to *out is the sign-extended word, stored
 * with `mov.w`. */
s32 FUN_060b79c4(u32 mask, u16 *out)
{
    u32 i;
    u16 v;

    for (i = 0; i < 0x00240000u; i++) {
        v = sh2_rd16(0x25890008u);
        if ((u16)((u16)v & (u16)mask) != 0) {
            *(volatile u16 *)out = v;
            return 0;
        }
    }
    return -3;
}
