/* ROM 0x060ACBA8 */
// @func 0x060acba8 DECOMPILED
#include "sh2.h"

/* Eight-bitfield longs in work RAM. */
#define G_060C3570 ((volatile u32 *)0x060C3570)
#define G_060C3590 (*(volatile u32 *)0x060C3590)

/* Clears the mask bits in all eight words of the table and in the extra
 * word at 0x060C3590. */
void FUN_060acba8(u32 mask)
{
    volatile u32 *p = G_060C3570;
    u32 nm = ~mask;
    u32 i;

    for (i = 0; i < 8; i++) {
        p[i] &= nm;
    }
    G_060C3590 &= nm;
}
