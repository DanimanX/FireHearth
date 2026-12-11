/* ROM 0x060BA674 */
// @func 0x060BA674 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 h, void *buf, u32 n);

/* Word variant of FUN_060ba5b0: width 4, result reloaded with `mov.l` from
 * the stack local. */
u32 FUN_060ba674(u32 h, u32 *out)
{
    u32 val;

    *out = FUN_060ba4dc(h, &val, 4);
    return val;
}
