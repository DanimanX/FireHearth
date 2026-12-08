/* ROM 0x060BA5B0 */
// @func 0x060BA5B0 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 h, void *buf, u32 n);

/* Reads one byte from handle `h` through FUN_060ba4dc() into an 8-byte stack
 * frame, stores the returned byte count at *out and returns the byte.  The
 * frame's second word receives the out-parameter (r5): the original compiler
 * homed that argument there, so the store is kept as observed behaviour. */
u32 FUN_060ba5b0(u32 h, u32 *out)
{
    u8 buf[8];

    *(u32 *)(buf + 4) = (u32)out;
    *out = FUN_060ba4dc(h, buf, 1);
    return buf[0];
}
