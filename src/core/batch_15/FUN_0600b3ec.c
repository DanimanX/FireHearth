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
typedef struct {
    s32 f00;
    s32 f04;
    s32 px;
    s32 py;
    s32 pz;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 ax;
    s32 ay;
    s32 az;
} Obj0600b3ec;

void FUN_0600b3ec(Obj0600b3ec *p)
{
    s32 vx = p->vx + p->ax;
    s32 vy;
    s32 vz;

    p->vx = vx;
    vy = p->vy + p->ay;
    p->vy = vy;
    vz = p->vz + p->az;
    p->vz = vz;
    p->px += vx;
    p->py += vy;
    p->pz += vz;
}
