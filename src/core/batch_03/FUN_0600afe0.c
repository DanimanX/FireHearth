/* ROM 0x0600AFE0 */
// @func 0x0600AFE0 DECOMPILED
#include "sh2.h"

/* Follows a relative link: the signed 16-bit index selects a 32-bit offset
 * from the table at p, and that offset is added to p. */
s32 FUN_0600afe0(s32 p, s16 i)
{
    return p + *(s32 *)(p + i * 4);
}
