/* ROM 0x060BB338 */
// @func 0x060BB338 DECOMPILED
#include "sh2.h"

/* Returns field(+0x04) * field(+0x2C) - field(+0x08).  The product is a plain
 * 32-bit `mul.l`, so only the low half of the signed product is used; the
 * routine saves and restores MACL around it. */
s32 FUN_060bb338(u32 *p)
{
    return (s32)p[1] * (s32)p[11] - (s32)p[2];
}
