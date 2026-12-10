/* ROM 0x060BA2DC */
// @func 0x060BA2DC DECOMPILED
#include "sh2.h"

/* Address/offset arithmetic: a * 24 + b.  The listing builds 24 as
 * ((a << 2) << 1) + (a << 4) and the final add is in the rts delay slot. */
u32 FUN_060ba2dc(u32 a, u32 b)
{
    return (a << 3) + (a << 4) + b;
}
