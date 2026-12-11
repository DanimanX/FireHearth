/* ROM 0x06014456 */
// @func 0x06014456 DECOMPILED
#include "sh2.h"

/* Wraps two 32-bit coordinates into a 0x01400000 x 0x00F00000 range, each
 * one relative to its own base word:
 *
 *   g = *(s32 *)0x060A1458;                 (pool literal, HIGH_WORK_RAM)
 *   v = *(s32 *)(p + 8) - g;                (`mov.l @(8,r4)` / `sub`)
 *   if (v < 0)          *(s32 *)(p + 8) = g + 0x01400000;
 *   else if (v > 0x01400000) *(s32 *)(p + 8) = g;
 *   g = *(s32 *)0x060A145C;
 *   v = *(s32 *)(p + 12) - g;
 *   if (v < 0)          *(s32 *)(p + 12) = g + 0x00F00000;
 *   else if (v > 0x00F00000) *(s32 *)(p + 12) = g;
 *
 * The comparisons are `cmp/pz` (v < 0) and `cmp/gt` against the pool words
 * 0x01400000 (at 0x060144B8) and 0x00F00000 (at 0x060144C0), both signed.
 * The second store of each pair is in a `bra`/`bf` path, and the second
 * base word is reloaded before the second half. */
typedef struct {
    s32 f00;
    s32 f04;
    s32 x;
    s32 y;
} Coord_06014456;

void FUN_06014456(Coord_06014456 *p)
{
    s32 g;
    s32 v;

    v = p->x - (g = *(volatile s32 *)0x060A1458);
    if (v < 0)
        p->x = g + 0x01400000;
    else if (v > 0x01400000)
        p->x = g;

    v = p->y - (g = *(volatile s32 *)0x060A145C);
    if (v < 0)
        p->y = g + 0x00F00000;
    else if (v > 0x00F00000)
        p->y = g;
}
