/* ROM 0x060B7808 */
// @func 0x060B7808 DECOMPILED
#include "sh2.h"

/* Returns a constant straight out of the literal pool; there is no memory
 * access at all. 0x25818000 is the cache-through alias (addr & 0x1FFFFFFF) of
 * 0x05818000, i.e. in the A-bus area the repo docs label "CD Block" - most
 * likely that block's register base, but docs/SATURN_HW_MAP.md only lists
 * 0x05800000-0x05800FFF and marks it "verify", so the offset is unconfirmed
 * and the plain value is kept. */
u32 FUN_060b7808(void)
{
    return 0x25818000;
}
