/* ROM 0x060B5CF4 */
// @func 0x060B5CF4 DECOMPILED
#include "sh2.h"

/* Widens a byte from a work-RAM table into a word, with interrupts masked.
 *   imask = (SR >> 4) & 15;            (`stc sr` / `shlr2` twice / `and #15`)
 *   SR = (SR & 0xFF0F) | 0xF0;         (pool word 0x060B5D2A = 0xFF0F,
 *                                       `or #240`, `ldc r0,sr`)
 *   r5 = arg2 + 0x060C46E8;            (pool 0x060B5D3C; the @(R0,Rn) form is
 *                                       unscaled, so this is a byte index)
 *   *(u32 *)arg1 = (u8)*(u8 *)r5;      (`mov.b @r5,r3` / `extu.b` / store)
 *   SR = (SR & 0xFF0F) | (imask << 4);
 *   `rts` with a `nop` delay slot: no return value.
 * sh2.h has no control-register accessors, so the SR read/write uses extern
 * helpers (`get_sr`/`set_sr` for `stc sr,r0` / `ldc r4,sr`) for clean C89
 * compatibility across SHC and GCC. */
extern u32 get_sr(void);   /* SH-2: stc sr,r0 */
extern void set_sr(u32 v); /* SH-2: ldc r4,sr */

void FUN_060b5cf4(u32 *out, u32 idx)
{
    u32 imask, sr;

    sr = get_sr(); /* stc sr,r0 */
    imask = (sr >> 4) & 15;
    sr = get_sr(); /* stc sr,r0 */
    sr = (sr & 0xFF0F) | 0xF0;
    set_sr(sr); /* ldc r4,sr */

    *out = *(u8 *)(0x060C46E8 + idx);

    sr = get_sr(); /* stc sr,r0 */
    sr = (sr & 0xFF0F) | (imask << 4);
    set_sr(sr); /* ldc r4,sr */
}
