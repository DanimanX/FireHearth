/* ROM 0x060A9B10 */
// @func 0x060A9B10 DECOMPILED
#include "sh2.h"

/* 0x06000344 holds a BIOS entry vector; same convention as FUN_0600ae10. */
#define G_06000344 (*(volatile u32 *)0x06000344)

/* SH-2 status register IMASK intrinsics from Hitachi SHC <machine.h>
 * (_builtin_get_imask / _builtin_set_imask). */
extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);

/* Saves the SR interrupt mask (IMASK = bits 7..4), forces the mask to 15,
 * invokes the BIOS routine in 0x06000344 with (-0x801, 0) (pool word 0xF7FF),
 * clears the flag byte at 0x060C0C79, then restores the saved IMASK. */
void FUN_060a9b10(void)
{
    int imask;

    imask = _builtin_get_imask();
    _builtin_set_imask(15);

    ((void (*)(s32, s32))G_06000344)(-0x801, 0);

    *(vu8 *)0x060C0C79 = 0;

    _builtin_set_imask(imask);
}
