/* ROM 0x060B8176 */
// @func 0x060B8176 DECOMPILED
#include "sh2.h"

/* `mov.l @r4,r4` then, in the delay slot of `rts`, `mov r4,r0`: return the
 * 32-bit word pointed to by the argument. r4 is read (as a pointer) before it
 * is overwritten, so it is a parameter, not a return slot. */
u32 FUN_060b8176(u32 *p)
{
    return *p;
}
