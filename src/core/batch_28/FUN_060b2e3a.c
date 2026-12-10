/* ROM 0x060B2E3A */
// @func 0x060B2E3A DECOMPILED
#include "sh2.h"

/* Runs FUN_060b391e inside a critical section.
 *
 * The current interrupt mask is taken from SR bits 4..7 (stc sr / shlr2 /
 * shlr2 / and #15), SR's mask field is then forced to 15 (clear with the
 * sign-extended halfword 0xFF0F, which leaves bits 0..3 and 8..31 intact,
 * then `or #240`), and the saved mask is restored on both exits (the listing
 * repeats the restore sequence in each arm).  FUN_060b391e's result is
 * truncated to a byte: zero is the failure path, which stores the halfword
 * 0x0D00 (word literal at 0x060B2F3A) through the pointer at 0x060C46C0 and
 * returns 0.  Success restores SR and returns 1.
 *
 * SR has no C-level equivalent in this toolchain, hence the inline stc/ldc
 * (same approach as src/core/batch_04/FUN_0602cde0.c). */
/* SH-2 status register access: get_sr() executes `stc sr, r0`;
 * set_sr(v) executes `ldc r4, sr`. */
extern u32 FUN_060b391e(void);
extern u32 get_sr(void);
extern void set_sr(u32 v);

#define G_060C46C0 (*(volatile u32 *)0x060C46C0)

s32 FUN_060b2e3a(void)
{
    u32 sr;
    u32 mask;

    sr = get_sr();
    mask = (sr >> 4) & 15u;

    sr = get_sr();
    set_sr((sr & 0xFF0Fu) | 0x00F0u);

    if ((u8)FUN_060b391e() == 0) {
        sr = get_sr();
        set_sr((sr & 0xFF0Fu) | (mask << 4));
        return 1;
    }

    *(volatile u16 *)G_060C46C0 = 0x0D00;

    sr = get_sr();
    set_sr((sr & 0xFF0Fu) | (mask << 4));
    return 0;
}
