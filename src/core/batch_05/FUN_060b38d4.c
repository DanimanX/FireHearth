/* ROM 0x060B38D4 */
// @func 0x060B38D4 MATCHING
#include "sh2.h"

/* Sign-extends the low byte of the argument and folds negatives back into a
 * non-negative result:  v >= 0 ? v : ~v + 17  (== 16 - v).  The result is
 * zero-extended to 16 bits in the rts delay slot. */
u32 FUN_060b38d4(s8 value)
{
    return (u16)(value < 0 ? (~value + 17) : value);
}
