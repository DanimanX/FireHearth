/* ROM 0x060BD950 */
// @func 0x060BD950 DECOMPILED
#include "sh2.h"

/* Builds one 32-bit control word from four flag/length pairs and writes it
 * back to the on-chip word at 0xFFFFFFB0 (`mov #-80,r6` sign-extends to
 * 0xFFFFFFB0; 0xFFFFFE00-0xFFFFFFFF is the SH7604 on-chip register window -
 * the exact register is not identified, same caveat as
 * src/core/batch_05/FUN_060bda8c.c).
 *
 *   v = *0xFFFFFFB0;                       -- `mov.l @r6,r5`, in the `bf/s`
 *                                             delay slot, so it always happens
 *   if ((p[2] & 1) == 1) { v &= 0xFFFFFFF7; v |= p[0]; }
 *   if ((p[2] & 8) == 8) { v &= 0xFFFFFFFE; v |= p[1]; }
 *   if ((p[2] & 2) == 2)   v &= 0xFFFFFFFB;
 *   if ((p[2] & 4) == 4)   v &= 0xFFFFFFFD;
 *   *0xFFFFFFB0 = v;                       -- store in the `rts` delay slot
 *
 * The masks are the `mov #-9 / -2 / -5 / -3` immediates.  p[2] is read four
 * separate times, hence the volatile pointer: the fields are at +0, +4 and +8
 * of the argument. */
#define G_FFFFFFB0 (*(volatile u32 *)0xFFFFFFB0)

void FUN_060bd950(volatile u32 *p)
{
    u32 v = G_FFFFFFB0;

    if ((p[2] & 1) == 1) {
        v &= 0xFFFFFFF7u;
        v |= p[0];
    }
    if ((p[2] & 8) == 8) {
        v &= 0xFFFFFFFEu;
        v |= p[1];
    }
    if ((p[2] & 2) == 2)
        v &= 0xFFFFFFFBu;
    if ((p[2] & 4) == 4)
        v &= 0xFFFFFFFDu;
    G_FFFFFFB0 = v;
}
