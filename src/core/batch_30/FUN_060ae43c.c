/* ROM 0x060AE43C */
// @func 0x060AE43C DECOMPILED
#include "sh2.h"

/* Programs the two 16-bit fields at 0x060C3540/0x060C3542 and the word at
 * 0x060C3544, setting bit 29 (0x20000000, bit offset 2 from MSB) of the
 * 32-bit register at 0x060C3568 before/after each update.
 *
 * Setting bit29 on `volatile Reg060C3568 *` causes SHC to emit calls to its
 * bitfield-insert runtime helper (FUN_060563cc) with r0 = 1, r1 = 0x0201
 * (width 1, bit offset 2 from MSB), and r2 = 0x060C3568, preserving r4-r7
 * across each call. */
typedef struct {
    u32 pad0  : 2;
    u32 bit29 : 1;
    u32 pad1  : 29;
} Reg060C3568;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} Reg060C3540;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3540 ((volatile Reg060C3540 *)0x060C3540)

void FUN_060ae43c(void)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile Reg060C3540 *p = G_060C3540;

    reg->bit29 = 1;
    p->f0 = (u16)((p->f0 & 0xFF00) | 3);

    reg->bit29 = 1;
    p->f0 = (u16)((p->f0 & 0x00FF) | 0x0200);

    reg->bit29 = 1;
    p->f2 = (u16)((p->f2 & 0xFF00) | 1);

    reg->bit29 = 1;
    p->f2 = (u16)(p->f2 & 0x00FF);

    reg->bit29 = 1;
    p->f4 = 4;

    reg->bit29 = 1;
}
