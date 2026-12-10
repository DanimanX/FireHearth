/* ROM 0x060B7AE0 */
// @func 0x060B7AE0 DECOMPILED
#include "sh2.h"

/* Reads the 12 bytes of 0x060C4748 into `dst` with the CPU interrupt mask
 * raised to 15, then restores the previous mask.
 *
 * Evidence:
 *   `stc sr,r0` / `shlr2`x2 / `and #15` saves the I0-I3 field in r5.
 *   `mov.w 0x60b7b18` is the mask literal 0xFF0F (sign-extended by `mov.w`),
 *   `and r3,r0` / `or #240,r0` / `ldc r0,sr` replaces the field with 0xF.
 *   pool 0x060B7B20 = 0x06055C34 is the r0/r1/r2 copy helper
 *   (`*in_r1 = *in_r2`), so `mov r4,r1` / r2 = 0x060C4748 (pool 0x060B7B1C)
 *   and `mov #12,r0` in the `jsr` delay slot mean 12 bytes are copied from
 *   0x060C4748 into the caller's buffer.
 *   The restore path rebuilds `(saved & 15) << 4` (`mov r5,r0` / `and #15` /
 *   `shll2`x2), ORs it with the current `sr & 0xFF0F` (`stc sr,r2` / same
 *   mask) and writes it back with `ldc r0,sr`.
 * sh2.h has no control-register accessors, so the `stc`/`ldc` pairs are
 * written as inline assembly (same approach as
 * src/core/batch_04/FUN_0602cde0.c). */
/* SH-2 status register helpers: get_sr() executes `stc sr,r0` and
 * set_sr(v) executes `ldc r4,sr`. */
extern u32 get_sr(void);
extern void set_sr(u32 v);
extern void FUN_06055c34(u32 count, void *dst, const void *src);

#define G_060C4748 0x060C4748u

void FUN_060b7ae0(void *dst)
{
    u32 sr;
    u32 saved;

    sr = get_sr();
    saved = (sr >> 4) & 15u;

    sr = (sr & 0xFF0Fu) | 0xF0u;
    set_sr(sr);

    FUN_06055c34(12, dst, (const void *)G_060C4748);

    sr = get_sr();
    sr = (saved << 4) | (sr & 0xFF0Fu);
    set_sr(sr);
}
