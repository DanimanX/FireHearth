/* ROM 0x060B30A0 */
// @func 0x060B30A0 DECOMPILED
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif

extern u8 FUN_060b391e(void);

#define G_060C46C0 (*(u8 * volatile *)0x060C46C0)

/* Masks interrupts, calls FUN_060b391e, and if it returns nonzero writes
   three byte parameters and 0x0500 into the buffer pointed to by 0x060C46C0.
   Restores the interrupt mask and returns 1 if FUN_060b391e returned 0,
   or 0 otherwise. */
u32 FUN_060b30a0(u8 param_a, u8 param_b, u8 param_c)
{
    int saved_imask;

    saved_imask = get_imask();
    set_imask(15);

    if (FUN_060b391e() == 0) {
        set_imask(saved_imask);
        return 1;
    }

    G_060C46C0[2] = param_a;
    G_060C46C0[3] = param_b;
    G_060C46C0[4] = param_c;
    *(u16 *)G_060C46C0 = 0x0500;

    set_imask(saved_imask);
    return 0;
}
