/* ROM 0x060BA5CC */
// @func 0x060BA5CC DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 h, void *buf, u32 n);

/* Halfword variant of FUN_060ba5b0: width 2, result reloaded with `mov.w`
 * (zero-extended) from the head of the 8-byte frame.  The second word of the
 * frame still receives the homed out-parameter, as in the original. */
u32 FUN_060ba5cc(u32 h, u32 *out)
{
    u8 buf[8];

    *(u32 *)(buf + 4) = (u32)out;
    *out = FUN_060ba4dc(h, buf, 2);
    return *(u16 *)buf;
}
