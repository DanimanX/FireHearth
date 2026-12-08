/* ROM 0x060B8152 */
// @func 0x060B8152 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b811c(u32, u32);

/* The offsets 0xA0 / 0xA8 come from `mov.w` pool words, relative to the
 * sub-object at *(arg1) + 0x34: with the +0xA0 word zero the object is idle
 * and this hands over to FUN_060b811c with the same two arguments (`bra` with
 * the pr reload in the delay slot); otherwise the +0xA8 accumulator is
 * advanced by arg 2. */
void FUN_060b8152(u32 p, u32 delta)
{
    u32 base = *(volatile u32 *)p + 0x34;

    if (*(volatile u32 *)(base + 0xA0) == 0) {
        FUN_060b811c(p, delta);
        return;
    }
    *(volatile u32 *)(base + 0xA8) += delta;
}
