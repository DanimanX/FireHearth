/* ROM 0x0600AFEC */
// @func 0x0600AFEC MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Indexed 32-bit load: r5 is sign extended from a halfword, shifted left by
 * two (`shll2`, i.e. x4) and used as the index of `mov.l @(r0,r4),r0` - the
 * base is r4 and the result is returned in r0. The element type is assumed to
 * be u32 (the load is a full long); nothing here constrains signedness, so u32
 * is kept. */
u32 FUN_0600afec(u8 *base, s16 index)
{
    return *(volatile u32 *)(base + (s32)index * 4);
}
