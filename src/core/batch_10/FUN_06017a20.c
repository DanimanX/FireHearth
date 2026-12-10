/* ROM 0x06017A20 */
// @func 0x06017A20 MATCHING
#include "sh2.h"

/* Range predicate on a 7-bit id: true for 8 and for the block 16..23,
 * false for everything else. */
s32 FUN_06017a20(u32 v)
{
    v &= 0x7F;

    return (v != 8 && (v < 16 || v > 23)) ? 0 : 1;
}
