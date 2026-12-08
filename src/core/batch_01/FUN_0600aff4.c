/* ROM 0x0600AFF4 */
// @func 0x0600AFF4 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Indexed 16-bit load, same shape as FUN_0600afec with a scale of 2:
 * r5 is sign extended, shifted left once and used by `mov.w @(r0,r4),r0`
 * against the base in r4. The halfword load sign extends into r0, so the
 * result is s32. */
s32 FUN_0600aff4(u8 *base, s16 index)
{
    return *(volatile s16 *)(base + (s32)index * 2);
}
