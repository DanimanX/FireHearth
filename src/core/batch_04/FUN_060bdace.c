/* ROM 0x060BDACE */
// @func 0x060BDACE DECOMPILED
#include "sh2.h"

/* `shll2` twice scales the argument by 16 (the stride of a 16-byte record),
 * `add #-116,r4` makes the address index*16 - 0x74, the word there is loaded
 * (`mov.l @r4,r4`) and ANDed with 2 -- `mov #2,r0` with `and r4,r0` in the delay
 * slot of `rts` -- so the routine returns bit 1 of that word.
 *
 * Caveat kept visible: for index < 8 the computed address wraps to the top of
 * the 32-bit space (0xFFFFFF8C and below), so the argument is not a plain
 * element index starting at 0. The routine is only reached through function
 * pointers (its address appears in the literal pools at 0x060BB094 and
 * 0x060BDBAC), and what those callers pass is unknown; the arithmetic above is
 * exactly what the bytes do, nothing is added or normalised. */
u32 FUN_060bdace(u32 index)
{
    u32 *p = (u32 *)(index * 16u - 116u);
    return *p & 2u;
}
