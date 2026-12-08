/* ROM 0x06017A20 */
// @func 0x06017A20 DECOMPILED
#include "sh2.h"

/* Range predicate on a 7-bit id: true for 8 and for the block 16..23,
 * false for everything else. Branch order in ROM is `== 8` (bt), then
 * `>= 16` (bf -> false), then `> 23` (bf -> true). */
s32 FUN_06017a20(u32 v)
{
    v &= 0x7F;

    if (v == 8)
        return 1;
    if (v >= 16 && v <= 23)
        return 1;
    return 0;
}
