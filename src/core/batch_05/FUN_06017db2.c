/* ROM 0x06017DB2 */
// @func 0x06017DB2 DECOMPILED
#include "sh2.h"

/* Splits the packed value in r4 into two byte fields:
 *   *r5 = bits [2:0]
 *   *r6 = bits [27:24]
 * The bit 31-28 nibble is discarded and nothing in between is used, so this
 * looks like unpacking two small enums out of one word. */
void FUN_06017db2(u32 packed, u8 *lo, u8 *hi)
{
    *lo = (u8)(packed & 7u);
    *hi = (u8)((packed >> 24) & 15u);
}
