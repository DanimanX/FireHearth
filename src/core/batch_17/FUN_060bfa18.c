/* ROM 0x060BFA18 */
// @func 0x060BFA18 DECOMPILED
#include "sh2.h"

/* Position update: `q = *(u32 *)p + 52` selects the sub-object (the
 * `add #52,r4` sits in the `bf/s` delay slot, so it runs on both paths) and
 * `*(u32 *)(outer + 0x140)` gives the mode record (`mov.w 0x60bfa30` = 0x140).
 *
 * The 38th byte of that record decides the increment: byte 8 of mode means the
 * full value is added to the offset at q+0x88, any other value half of it
 * (32-bit `shlr`). The q+0x78 position always advances by arg & ~1 (the
 * `shlr`/`shll` pair). When it reaches the limit at q+0x74 it wraps by
 * subtracting q+0x70 with bit 0 cleared. `mov.w 0x60bfa76` = 0x88. */
void FUN_060bfa18(u32 *p, u32 v)
{
    u32 outer = *p;
    u8 *q = (u8 *)(outer + 52);
    u32 mode = *(vu32 *)(outer + 0x140);
    u32 half;
    u32 step;

    if (*(volatile u8 *)(mode + 38) == 8)
        half = v;
    else
        half = v >> 1;

    step = (v >> 1) << 1;

    *(vu32 *)(q + 0x88) += half;
    *(vu32 *)(q + 0x78) += step;

    if (*(vu32 *)(q + 0x78) >= *(vu32 *)(q + 0x74))
        *(vu32 *)(q + 0x78) -= (*(vu32 *)(q + 0x70) >> 1) << 1;
}
