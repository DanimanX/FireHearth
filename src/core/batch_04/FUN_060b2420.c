/* ROM 0x060B2420 */
// @func 0x060B2420 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b7ae0(u32 arg);

/* Pass-through wrapper plus a fixed return: the argument registers are left
 * untouched, FUN_060b7ae0 (0x38 bytes) is called with the caller's r4, and the
 * function then returns 0 (`mov #0,r0` in the delay slot of `rts`). The callee
 * really does consume r4 -- it does `mov r4,r1` before its own call into
 * FUN_06055c34 -- so the incoming register is declared as a parameter and
 * forwarded rather than invented. */
s32 FUN_060b2420(u32 arg)
{
    FUN_060b7ae0(arg);
    return 0;
}
