/* ROM 0x060B1BC4 */
// @func 0x060B1BC4 DECOMPILED
#include "sh2.h"

/* High half of the argument, sign-extended back to 32 bits: logical shift
 * right by 16, then `exts.w` in the `rts` delay slot. */
s32 FUN_060b1bc4(u32 x)
{
    return (s16)(x >> 16);
}
