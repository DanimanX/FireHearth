/* ROM 0x060ACA88 */
// @func 0x060aca88 DECOMPILED
#include "sh2.h"

/* Writes the three fields of the arguments into the control halfword at
 * 0x060C3528, setting the flag bit at 0x060C3568 (bit 31, MSB) before each
 * update:
 *
 *   r4 (arg 1) -> bits 0..3   (mask 0xFFF0, `(u8)a`)
 *   r5 (arg 2) -> bit 5       (mask 0xFFDF, `(u8)b << 5`)
 *   r6 (arg 3) -> bit 4       (mask 0xFFEF, `(u8)c << 4`)
 *
 * Setting bit31 of CoffFlags at 0x060C3568 causes SHC to emit a call to its
 * bitfield-insert runtime helper (FUN_060563cc) with r0 = 1, r1 = 1, and
 * r2 = 0x060C3568, preserving r4-r6 across each call.  Nothing is returned. */
typedef struct {
    u32 bit31 : 1;
    u32 pad   : 31;
} CoffFlags;

#define G_060C3568 ((volatile CoffFlags *)0x060C3568)
#define G_060C3528 (*(volatile u16 *)0x060C3528)

void FUN_060aca88(u32 a, u32 b, u32 c)
{
    G_060C3568->bit31 = 1;
    G_060C3528 = (u16)((G_060C3528 & 0xFFF0) | (u8)a);

    G_060C3568->bit31 = 1;
    G_060C3528 = (u16)((G_060C3528 & 0xFFDF) | ((u8)b << 5));

    G_060C3568->bit31 = 1;
    G_060C3528 = (u16)((G_060C3528 & 0xFFEF) | ((u8)c << 4));
}
