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
 * sh2.h has no control-register accessors, so the SR read/write uses the same
 * inline assembly as FUN_0602CDE0. */
void FUN_060b5cf4(u32 *out, u32 idx)
{
    u32 imask, sr;

    __asm__ ("stc sr,%0" : "=r"(sr));
    imask = (sr >> 4) & 15;
    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0xFF0F) | 0xF0;
    __asm__ ("ldc %0,sr" : : "r"(sr));

    *out = *(u8 *)(0x060C46E8 + idx);

    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0xFF0F) | (imask << 4);
    __asm__ ("ldc %0,sr" : : "r"(sr));
}
