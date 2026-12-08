/* ROM 0x06026884 */
// @func 0x06026884 DECOMPILED
#include "sh2.h"

/* Indexed lookup: the u16 at 0x060BFBCC indexes a signed-byte table at
 * 0x060BFBDE. A non-zero entry replaces the index; the entry is
 * sign-extended (`exts.b`) before the `mov.w` store, so 0xFF stores as
 * 0xFFFF, not 0x00FF.
 *
 * The sign extension is spelled out in C rather than left to an `s8` load:
 * the local sh-elf-gcc 13.3.0 emits a zero-extending `mov.b` for
 * `*(volatile s8 *)` and drops the `exts.b`, which would change the stored
 * value. The ROM extends explicitly too (mov.b; exts.b; tst; ...; exts.b;
 * mov.w). */
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)
#define G_060BFBDE_AT(i) (*(volatile u8 *)(0x060BFBDEu + (u32)(i)))

void FUN_06026884(void)
{
    u16 idx = G_060BFBCC;
    u8 b = G_060BFBDE_AT(idx);
    s32 v;

    if (b == 0)
        return;
    v = (s32)b;
    if (b & 0x80)           /* exts.b */
        v -= 0x100;
    G_060BFBCC = (u16)v;    /* mov.w: low half-word of the extended value */
}
