/* ROM 0x0602DE08 */
// @func 0x0602DE08 MATCHING
#include "sh2.h"

/* Constant getter: `rts` / `mov #42,r0` (00 0b e0 2a). The `mov` sits in the
 * return delay slot, so r0 = 42. */
s32 FUN_0602de08(void)
{
    return 42;
}
