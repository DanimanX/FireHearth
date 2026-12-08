/* ROM 0x060A9B10 */
// @func 0x060A9B10 DECOMPILED
#include "sh2.h"

/* 0x06000344 holds a BIOS entry vector; same convention as FUN_0600ae10. */
#define G_06000344 (*(volatile u32 *)0x06000344)

/* Saves the SR interrupt mask (IMASK = bits 7..4), forces the mask to 15
 * (`or #0xF0` after `and 0xFF0F`, the pool word at 0x060A9B52), invokes the
 * BIOS routine in 0x06000344 with (-0x2001, 0) -- the `mov.w` pool word is
 * 0xF7FF -- clears the flag byte at 0x060C0C79, then re-reads SR and puts the
 * saved IMASK nibble back. Both SR accesses are inline asm: sh2.h has no
 * control-register accessors. */
void FUN_060a9b10(void)
{
    u32 mask;
    u32 sr;

    __asm__ ("stc sr,%0" : "=r"(sr));
    mask = (sr >> 4) & 15;

    sr &= 0x0000FF0Fu;
    sr |= 0xF0;
    __asm__ ("ldc %0,sr" : : "r"(sr));

    ((void (*)(s32, s32))G_06000344)(-0x2001, 0);

    *(vu8 *)0x060C0C79 = 0;

    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0x0000FF0Fu) | (mask << 4);
    __asm__ ("ldc %0,sr" : : "r"(sr));
}
