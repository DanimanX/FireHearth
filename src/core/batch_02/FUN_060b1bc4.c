/* ROM 0x060B1BC4 */
// @func 0x060B1BC4 MATCHING
#include "sh2.h"

/* Arithmetic shift right by 16 (fixed-point 16.16 to signed integer):
 * SH-2 has no 16-bit arithmetic right shift, so SHC emits `mov r4,r0`,
 * `shlr16 r0`, and `exts.w r0,r0` in the `rts` delay slot. */
s32 FUN_060b1bc4(s32 x)
{
    return x >> 16;
}
