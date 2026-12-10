/* ROM 0x060B2C18 */
// @func 0x060B2C18 DECOMPILED
#include "sh2.h"

/* Saves the SR interrupt mask, raises it to 15, runs FUN_060b391e and either
 * commits a two-byte command packet or just restores the mask.
 *
 *   060B2C20  *(u8 *)(sp+4) = arg1;  *(u8 *)sp = arg2   (byte spills)
 *   060B2C24  r14 = (sr >> 4) & 0xF                     -- saved IMASK
 *   060B2C2E  sr = (sr & 0xFF0F) | 0xF0                 -- IMASK = 15
 *   060B2C38  bsr FUN_060b391e
 *   060B2C3C  extu.b r0,r0 / tst
 *             r0 == 0 -> restore IMASK, return 1
 *             r0 != 0 -> 060B2C5E:
 *                 p = *(u32 *)0x060C46C0          (pool 0x060B2C98)
 *                 p[2] = arg1;  p[3] = arg2;
 *                 *(u16 *)p = 0x8700              -- inline half 0x060B2CA0
 *                 restore IMASK, return 0
 *
 * `stc sr` / `ldc r0,sr` have no C-level equivalent in this toolchain (sh2.h
 * carries no control-register accessors), so they are written as inline
 * assembly, the same way src/core/batch_04/FUN_0602cde0.c reads VBR.  The
 * mask is rebuilt from a fresh `stc sr` in both exits, exactly as the listing
 * does at 0x060B2C4A and 0x060B2C80. */
#define G_060C46C0 (*(volatile u32 *)0x060C46C0)

/* SH-2 status register helpers: get_sr() executes `stc sr,r0` and
 * set_sr(v) executes `ldc r4,sr`. */
extern u32 get_sr(void);
extern void set_sr(u32 v);
extern u32 FUN_060b391e(void);

u32 FUN_060b2c18(u32 a, u32 b)
{
    u8 ba = (u8)a;
    u8 bb = (u8)b;
    u32 imask;
    u32 sr;

    sr = get_sr();
    imask = (sr >> 4) & 0xF;
    sr = (sr & 0xFF0Fu) | 0xF0u;
    set_sr(sr);
    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFF0Fu) | (imask << 4);
        set_sr(sr);
        return 1;
    }
    {
        u8 *p = (u8 *)G_060C46C0;

        p[2] = ba;
        p[3] = bb;
        *(volatile u16 *)p = 0x8700;
    }
    sr = get_sr();
    sr = (sr & 0xFF0Fu) | (imask << 4);
    set_sr(sr);
    return 0;
}
