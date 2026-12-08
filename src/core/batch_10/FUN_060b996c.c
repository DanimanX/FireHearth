/* ROM 0x060B996C */
// @func 0x060B996C DECOMPILED
#include "sh2.h"

/* The pool word loaded by `mov.w 0x060B99C4,r0` is 0xFE16; `mov.w` sign
 * extends it, so the byte address really is 0xFFFFFE16 — the SH7604 on-chip
 * FRT timer control register (TCR, internal I/O at 0xFFFFFE00..). */
#define FRT_TCR (*(volatile u8 *)0xFFFFFE16)

#define G_060C47E4 (*(volatile u32 *)0x060C47E4)
#define G_060C47E8 (*(volatile u16 *)0x060C47E8)

/* Read-modify-writes the low two bits of TCR to 2 (clock select), then clears
 * the two state cells. The `rts` carries the last halfword store. */
void FUN_060b996c(void)
{
    FRT_TCR = (FRT_TCR & 0xFCu) | 2u;
    G_060C47E4 = 0;
    G_060C47E8 = 0;
}
