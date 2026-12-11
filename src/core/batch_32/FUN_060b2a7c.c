/* ROM 0x060B2A7C */
// @func 0x060B2A7C DECOMPILED
#include "sh2.h"

extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);

extern u8 FUN_060b2ddc(void);
extern u8 FUN_060b2e3a(void);
extern u8 FUN_060b391e(void);

#define G_060C46C0 (*(u8 * volatile *)0x060C46C0)

/* Masks interrupts, waits for the sound command buffer and driver state
   to become ready, writes command 0x0800 with param_byte twice, waits for
   completion, and restores the interrupt mask. */
u32 FUN_060b2a7c(u8 param_byte)
{
    int saved_imask;

    saved_imask = _builtin_get_imask();
    _builtin_set_imask(15);

    do {
    } while (FUN_060b2ddc() == 1);

    while (*(volatile u16 *)G_060C46C0 != 0) {
    }

    do {
    } while (FUN_060b2e3a() == 1);

    while (*(volatile u16 *)G_060C46C0 != 0) {
    }

    do {
    } while (FUN_060b391e() == 0);

    G_060C46C0[2] = param_byte;
    *(volatile u16 *)G_060C46C0 = 0x0800;

    while (*(volatile u16 *)G_060C46C0 != 0) {
    }

    do {
    } while (FUN_060b391e() == 0);

    G_060C46C0[2] = param_byte;
    *(volatile u16 *)G_060C46C0 = 0x0800;

    while (*(volatile u16 *)G_060C46C0 != 0) {
    }

    _builtin_set_imask(saved_imask);
    return 0;
}
