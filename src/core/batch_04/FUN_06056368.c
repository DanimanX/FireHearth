/* ROM 0x06056368 */
// @func 0x06056368 DECOMPILED
#include "sh2.h"

extern void FUN_060564ac(u32 dst, u32 src);

/* String copy wrapper; the callee is the 4-bytes-at-a-time strcpy at
 * 0x060564AC, which reads its pointers from **r0 and r1** (`mov r0,r4` /
 * `mov.b @r1+,r0`), matching FUN_06055d2c. The wrapper sets them up with
 * `mov r5,r1` just before the call-target load and `mov r4,r0` in the `jsr`
 * delay slot.
 *
 * C cannot choose r0/r1 for arguments, so the call is written as ordinary
 * forwarding: the C-level meaning is exact, but GCC emits a bare tail call and
 * the r0/r1 setup is a codegen loss that plain C cannot recover. */
void FUN_06056368(u32 dst, u32 src)
{
    FUN_060564ac(dst, src);
}
