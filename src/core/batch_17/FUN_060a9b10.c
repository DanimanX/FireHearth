/* ROM 0x060A9B10 */
// @func 0x060A9B10 DECOMPILED
#include "sh2.h"

/* 0x06000344 holds a BIOS entry vector; same convention as FUN_0600ae10. */
#define G_06000344 (*(volatile u32 *)0x06000344)

/* SH-2 status register helpers: get_sr() executes `stc sr,r0` and
 * set_sr(v) executes `ldc r4,sr`. */
extern u32 get_sr(void);
extern void set_sr(u32 v);

/* Saves the SR interrupt mask (IMASK = bits 7..4), forces the mask to 15
 * (`or #0xF0` after `and 0xFF0F`, the pool word at 0x060A9B52), invokes the
 * BIOS routine in 0x06000344 with (-0x2001, 0) -- the `mov.w` pool word is
 * 0xF7FF -- clears the flag byte at 0x060C0C79, then re-reads SR and puts the
 * saved IMASK nibble back. */
void FUN_060a9b10(void)
{
    u32 mask;
    u32 sr;

    sr = get_sr();
    mask = (sr >> 4) & 15;

    sr &= 0x0000FF0Fu;
    sr |= 0xF0;
    set_sr(sr);

    ((void (*)(s32, s32))G_06000344)(-0x2001, 0);

    *(vu8 *)0x060C0C79 = 0;

    sr = get_sr();
    sr = (sr & 0x0000FF0Fu) | (mask << 4);
    set_sr(sr);
}
