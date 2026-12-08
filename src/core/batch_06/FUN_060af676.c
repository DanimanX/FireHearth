/* ROM 0x060AF676 */
// @func 0x060AF676 DECOMPILED
#include "sh2.h"

/* The u16 half-word is latched in work RAM before FUN_060aea80() runs with
 * the same value zero-extended. */
#define G_060C3C5E (*(volatile u16 *)0x060C3C5E)

extern void FUN_060aea80(u32 a0);

void FUN_060af676(u32 a0)
{
    G_060C3C5E = (u16)a0;
    FUN_060aea80(a0 & 0xFFFF);
}
