/* ROM 0x0601DEEC */
// @func 0x0601DEEC DECOMPILED
#include "sh2.h"

/* True when both flag bytes at +16 and +17 are zero; each one is tested with
 * `tst r0,r0` / `bf` and the success value 1 is materialised in the `rts`
 * delay slot. Offsets 16/17 are out of the `mov.b @(disp,r4)` range, which is
 * why both loads go through r0. */
u32 FUN_0601deec(u8 *o)
{
    if (o[16] != 0 || o[17] != 0)
        return 0;
    return 1;
}
