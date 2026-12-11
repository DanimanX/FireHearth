/* ROM 0x060BA5B0 */
// @func 0x060BA5B0 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 h, void *buf, u32 n);

/* Reads one signed byte from handle `h` through FUN_060ba4dc(), stores the
 * returned byte count at *out and returns the sign-extended byte. */
s32 FUN_060ba5b0(u32 h, u32 *out)
{
    s8 val;

    *out = FUN_060ba4dc(h, &val, 1);
    return val;
}
