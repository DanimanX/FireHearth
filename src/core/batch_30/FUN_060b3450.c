/* ROM 0x060B3450 */
// @func 0x060B3450 DECOMPILED
#include "sh2.h"

/* Runs a probe with interrupts masked and reports whether it failed.
 *   `mov.b r4,@r15` keeps the low byte of the argument.
 *   imask = (SR >> 4) & 15;            (`stc sr,r0` / `shlr2` twice / `and #15`)
 *   SR = (SR & 0xFF0F) | 0xF0;         (`stc sr` / pool word 0x060B3500 =
 *                                       0xFF0F / `or #240` / `ldc r0,sr`),
 *                                      i.e. IMASK is raised to 15.
 *   `bsr FUN_060B391E` (no argument set); `extu.b r0,r0` then `tst`:
 *     result 0  -> restore SR to (SR & 0xFF0F) | (imask << 4), return 1.
 *     non-zero  -> r3 = *(u32 *)0x060C46C0 (pool 0x060B3504); *(u8 *)(r3+2)
 *                  = the saved argument byte; then reload r3 and
 *                  *(u16 *)r3 = 0x8600 (pool 0x060B3508); restore SR the
 *                  same way and return 0.
 * The MMIO-free SR access needs the assembler; sh2.h exposes no control
 * register accessors, so the same `stc sr` / `ldc %0,sr` inline assembly is
 * used as in FUN_0602CDE0. */
extern u8 FUN_060b391e(void);

u32 FUN_060b3450(u32 arg)
{
    u32 imask, sr;

    __asm__ ("stc sr,%0" : "=r"(sr));
    imask = (sr >> 4) & 15;
    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0xFF0F) | 0xF0;
    __asm__ ("ldc %0,sr" : : "r"(sr));

    if ((u8)FUN_060b391e() == 0) {
        __asm__ ("stc sr,%0" : "=r"(sr));
        sr = (sr & 0xFF0F) | (imask << 4);
        __asm__ ("ldc %0,sr" : : "r"(sr));
        return 1;
    }

    *(u8 *)(*(u32 *)0x060C46C0 + 2) = (u8)arg;
    *(u16 *)(*(u32 *)0x060C46C0) = 0x8600;

    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0xFF0F) | (imask << 4);
    __asm__ ("ldc %0,sr" : : "r"(sr));
    return 0;
}
