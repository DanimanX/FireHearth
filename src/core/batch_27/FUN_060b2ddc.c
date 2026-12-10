/* ROM 0x060B2DDC */
// @func 0x060b2ddc DECOMPILED
#include "sh2.h"

/* Runs FUN_060b391e with interrupts masked, then restores the old SR.
 *
 *   mask = (sr >> 4) & 15;                  -- `stc sr,r0` / 2x shlr2 / and #15
 *   sr = (sr & 0xFF0F) | 0xF0;              -- `mov.w` literal 0xFF0F, or #240
 *   if ((u8)FUN_060b391e() != 0) {          -- `extu.b r0,r0` / `tst` / `bf`
 *       *(u16 *)(*(u32 *)0x060C46C0) = 0x0C00;  -- pool literal 0x0C00
 *       sr = (sr & 0xFF0F) | (mask << 4);
 *       return 0;                           -- `mov #0,r0` + rts
 *   }
 *   sr = (sr & 0xFF0F) | (mask << 4);
 *   return 1;                               -- `mov #1,r0`
 *
 * The SR accesses have no C-level equivalent in this toolchain and use
 * extern helpers (`get_sr`/`set_sr` for `stc sr,r0` / `ldc r4,sr`) for clean
 * C89 compatibility across SHC and GCC.  The second `stc sr` re-reads SR after
 * the mask was forced to 15, so the restore keeps every other bit as it is
 * at that moment. */
#define G_060C46C0 (*(volatile u32 *)0x060C46C0)

extern u32 FUN_060b391e(void);
extern u32 get_sr(void);   /* SH-2: stc sr,r0 */
extern void set_sr(u32 v); /* SH-2: ldc r4,sr */

u32 FUN_060b2ddc(void)
{
    u32 sr;
    u32 mask;

    sr = get_sr(); /* stc sr,r0 */
    mask = (sr >> 4) & 15;

    set_sr((sr & 0xFF0Fu) | 0xF0u); /* ldc r4,sr */

    if ((u8)FUN_060b391e() == 0) {
        sr = get_sr(); /* stc sr,r0 */
        set_sr((sr & 0xFF0Fu) | (mask << 4)); /* ldc r4,sr */
        return 1;
    }

    *(volatile u16 *)G_060C46C0 = 0x0C00;

    sr = get_sr(); /* stc sr,r0 */
    set_sr((sr & 0xFF0Fu) | (mask << 4)); /* ldc r4,sr */
    return 0;
}
