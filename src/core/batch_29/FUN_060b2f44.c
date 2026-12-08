/* ROM 0x060B2F44 */
// @func 0x060B2F44 DECOMPILED
#include "sh2.h"

/* Queues one byte for the sound driver while raising the SR interrupt mask to
 * 15, and restores the saved mask on the way out.
 *
 * Evidence:
 *   `stc sr,r0` / `shlr2` / `shlr2` / `and #15,r0` saves IMASK in r14; then
 *   `stc sr,r0` / `and r3,r0` with inline pool word 0x060B2FF4 = 0xFF0F /
 *   `or #240,r0` / `ldc r0,sr` forces IMASK to 15.  sh2.h has no
 *   control-register accessors, so both accesses are inline asm (same pattern
 *   as src/core/batch_17/FUN_060a9b10.c).
 *   `bsr 0x060B391E` (FUN_060b391e, no arguments) returns a status byte; after
 *   `extu.b` it is tested with `tst r0,r0` and a non-zero result branches to
 *   the store path.
 *   Both exits rebuild SR as `(sr & 0xFF0F) | (saved << 4)` (`and #15`,
 *   `shll2`, `shll2`, `stc sr`, `and`, `or`, `ldc`).
 *   The store path uses the pointer held at pool 0x060B2FF8 = 0x060C46C0:
 *   the byte argument goes to pointer+2 (`add #2,r3`) and the inline pool word
 *   0x060B2FF6 = 0x0200 is stored as a halfword at pointer+0.  The pointer is
 *   re-loaded from 0x060C46C0 before each of the two stores.
 *   Return value is 1 on the status path and 0 on the store path. */
extern u32 FUN_060b391e(void);

#define G_060C46C0 (*(u32 *)0x060C46C0)

u32 FUN_060b2f44(u32 value)
{
    u32 saved;
    u32 sr;

    __asm__ ("stc sr,%0" : "=r"(sr));
    saved = (sr >> 4) & 15;

    sr &= 0x0000FF0Fu;
    sr |= 0xF0;
    __asm__ ("ldc %0,sr" : : "r"(sr));

    if ((u8)FUN_060b391e() == 0) {
        __asm__ ("stc sr,%0" : "=r"(sr));
        sr = (sr & 0x0000FF0Fu) | (saved << 4);
        __asm__ ("ldc %0,sr" : : "r"(sr));
        return 1;
    }

    *(u8 *)(G_060C46C0 + 2) = (u8)value;
    *(u16 *)(G_060C46C0) = 0x0200;

    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0x0000FF0Fu) | (saved << 4);
    __asm__ ("ldc %0,sr" : : "r"(sr));
    return 0;
}
