/* ROM 0x06009E12 */
// @func 0x06009E12 DECOMPILED
#include "sh2.h"

/* Sign test on a byte field: 0x0089 is loaded from the literal pool into r0
 * (`mov.w 0x6009ed6,r0`), added to the pointer argument, and the byte is read
 * with `mov.b @(r0,r4),r3` -- which sign-extends -- so `cmp/pl r3` is the
 * signed "> 0" test. The positive case branches to `mov #0,r0`; the fall-through
 * returns 1. Net effect: 1 when the byte is zero or negative, 0 when positive.
 * What the byte at p+0x89 means is unknown. */
u32 FUN_06009e12(u32 base)
{
    return *(volatile s8 *)(base + 0x89) > 0 ? 0u : 1u;
}
