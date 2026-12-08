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
void FUN_06014456(u8 *p)
{
    s32 g;
    s32 v;

    g = *(volatile s32 *)0x060A1458;
    v = *(volatile s32 *)(p + 8) - g;
    if (v < 0)
        *(volatile s32 *)(p + 8) = g + 0x01400000;
    else if (v > 0x01400000)
        *(volatile s32 *)(p + 8) = g;

    g = *(volatile s32 *)0x060A145C;
    v = *(volatile s32 *)(p + 12) - g;
    if (v < 0)
        *(volatile s32 *)(p + 12) = g + 0x00F00000;
    else if (v > 0x00F00000)
        *(volatile s32 *)(p + 12) = g;
}
