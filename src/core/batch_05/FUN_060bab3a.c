/* ROM 0x060BAB3A */
// @func 0x060BAB3A DECOMPILED
#include "sh2.h"

/* Resets two fields of the object in r4 and reports the previous state:
 *   +0x18 = arg1
 *   +0x1C = 0
 *   old   = +0x34, cleared if it was 6
 * The return value is the state read before the conditional clear. */
s32 FUN_060bab3a(u32 *p, u32 v)
{
    s32 old;

    p[6] = v;               /* +0x18 */
    p[7] = 0;               /* +0x1C */
    old = (s32)p[13];       /* +0x34 */
    if (old == 6)
        p[13] = 0;
    return old;
}
