/* ROM 0x060B7814 */
// @func 0x060B7814 DECOMPILED
#include "sh2.h"

/* Reads a status word from 0x25890008 — an address outside the documented
 * Saturn map (see tools/inspect_func.py regions), kept verbatim from the
 * pool entry at 0x060B7834 — ORs it into the work-RAM word at 0x060C4744,
 * then tail-calls the setter FUN_060b7828 with arg 1 bit 0 forced on. */
#define G_060C4744 (*(volatile u16 *)0x060C4744)
#define G_25890008 (*(volatile u16 *)0x25890008)

extern void FUN_060b7828(u32 a0);

void FUN_060b7814(u32 a0)
{
    G_060C4744 |= G_25890008;
    FUN_060b7828(a0 | 1);
}
