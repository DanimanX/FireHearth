/* ROM 0x0600F82E */
// @func 0x0600F82E MATCHING
#include "sh2.h"

/* 2D Euler integration step: vx += ax, vy += ay, x += vx, y += vy.
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed). */
typedef struct {
    s32 f00;
    s32 f04;
    s32 x;
    s32 y;
    s32 f10;
    s32 vx;
    s32 vy;
    s32 f1c;
    s32 ax;
    s32 ay;
} Phys_0600f82e;

void FUN_0600f82e(Phys_0600f82e *p)
{
    s32 vx = p->vx + p->ax;
    s32 vy;

    p->vx = vx;
    vy = p->vy + p->ay;
    p->vy = vy;
    p->x += vx;
    p->y += vy;
}
