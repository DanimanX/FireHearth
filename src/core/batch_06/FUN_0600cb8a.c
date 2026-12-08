/* ROM 0x0600CB8A */
// @func 0x0600CB8A DECOMPILED
#include "sh2.h"

/* Object +0x6C holds a pointer (0 when unused); its byte +0x5D carries a
 * one-bit flag. */
u32 FUN_0600cb8a(u8 *a0)
{
    u8 *p = *(u8 **)(a0 + 0x6C);

    if (p == 0)
        return 0;
    return p[0x5D] & 1;
}
