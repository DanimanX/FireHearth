/* ROM 0x0600B3EC */
// @func 0x0600B3EC DECOMPILED
#include "sh2.h"

/* Integrates three velocity-ish 32-bit fields into their position partners:
 *   p->vel[0] += p->acc[0];  (0x14 += 0x20)
 *   p->vel[1] += p->acc[1];  (0x18 += 0x24)
 *   p->vel[2] += p->acc[2];  (0x1C += 0x28)
 *   p->pos[0] += p->vel[0];  (0x08 += 0x14)
 *   p->pos[1] += p->vel[1];  (0x0C += 0x18)
 *   p->pos[2] += p->vel[2];  (0x10 += 0x1C, the store sits in the `rts`
 *                             delay slot)
 * The leading `bra 0x0600B3F0` / `nop` is a branch onto the next instruction
 * (a leftover of the compiler's block layout), so the body starts immediately.
 * The field roles are inferred from the += chain; nothing is returned. */
void FUN_0600b3ec(u8 *p)
{
    s32 vx = *(volatile s32 *)(p + 0x14) + *(volatile s32 *)(p + 0x20);
    s32 vy = *(volatile s32 *)(p + 0x18) + *(volatile s32 *)(p + 0x24);
    s32 vz = *(volatile s32 *)(p + 0x1c) + *(volatile s32 *)(p + 0x28);

    *(volatile s32 *)(p + 0x14) = vx;
    *(volatile s32 *)(p + 0x18) = vy;
    *(volatile s32 *)(p + 0x1c) = vz;
    *(volatile s32 *)(p + 0x08) = *(volatile s32 *)(p + 0x08) + vx;
    *(volatile s32 *)(p + 0x0c) = *(volatile s32 *)(p + 0x0c) + vy;
    *(volatile s32 *)(p + 0x10) = *(volatile s32 *)(p + 0x10) + vz;
}
