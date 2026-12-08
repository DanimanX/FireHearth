/* ROM 0x060565D2 */
// @func 0x060565D2 DECOMPILED
#include "sh2.h"

/* Scale helper: value << 14 (2+2+2 in the body plus 8 in the `rts` delay
 * slot). Kept as a shift expression so the same instruction run appears. */
u32 FUN_060565d2(u32 x)
{
    return x << 14;
}
