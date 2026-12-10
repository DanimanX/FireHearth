/* ROM 0x060B7DA4 */
// @func 0x060B7DA4 DECOMPILED
#include "sh2.h"

extern void FUN_060b998c(void);
extern void FUN_060bf426(void);

/* Frame counter in High Work RAM (pool literal 0x060C4754). */
#define P_060C4754 (*(u32 *)0x060C4754)

/* The interrupt-mask dance is the same idiom as FUN_060b2b9e: `stc sr` saved
 * in r14 as (sr >> 4) & 15, the mask raised with `and 0xFF0F` (mov.w word at
 * 0x060B7E2E) + `or #240`, and restored as (sr & 0xFF0F) | (saved << 4).
 * sh2.h has no control-register accessor, so the transfers use extern helpers. */
extern u32 get_sr(void);     /* SH-2: stc sr,r0 */
extern void set_sr(u32 val); /* SH-2: ldc r4,sr */

/* Bumps the frame counter and runs the two per-frame helpers with interrupts
 * masked; the counter is read, incremented and stored back through the same
 * pool literal (`mov.l @r2,r2` / `add #1,r2` / `mov.l r2,@r3`). */
void FUN_060b7da4(void)
{
    u32 saved;

    saved = (get_sr() >> 4) & 15;
    set_sr((get_sr() & 0xFF0F) | 0x00F0);
    P_060C4754 = P_060C4754 + 1;
    FUN_060b998c();
    FUN_060bf426();
    set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
}
