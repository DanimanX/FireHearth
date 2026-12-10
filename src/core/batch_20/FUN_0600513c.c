/* ROM 0x0600513C */
// @func 0x0600513C DECOMPILED
#include "sh2.h"

#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)

extern u32 get_vbr(void); /* SH-2: stc vbr,r0 */

/* Appends two words to the growing table at 0x060A6CE8 and installs four
 * VBR-relative vector slots.
 *
 * The table index comes from a byte counter at 0x0607AF8C: the listing reads
 * it, stores `counter + 1`, then subtracts one again and zero-extends
 * (`extu.b`), so the index used is the *old* byte value, scaled by four
 * (`shll2`) and added to the table base 0x060A6CE8.
 *
 * The slots written through `stc vbr,r4` are +0x10, +0x18, +0x24 and +0x28,
 * i.e. the same four entries as FUN_0602cde0 installs (general illegal
 * instruction, 0x18, user break, 0x28). The four handler addresses and the
 * two appended words (0x00010305, 0x0001030B) are pool literals; the second
 * append is in the delay slot of `rts`, so it happens on the way out.
 *
 * `stc vbr` has no C spelling in this toolchain, so it is declared as an
 * extern helper (`get_vbr`) for clean C89 compatibility across SHC and GCC. */
void FUN_0600513c(void)
{
    u32 vbr;
    u8 n;

    vbr = get_vbr(); /* stc vbr,r0 */

    n = G_0607AF8C;
    G_0607AF8C = (u8)(n + 1);
    *(volatile u32 *)(0x060A6CE8 + (u32)n * 4) = 0x00010305u;

    *(volatile u32 *)(vbr + 16) = 0x0600500Eu;
    *(volatile u32 *)(vbr + 24) = 0x060050B8u;
    *(volatile u32 *)(vbr + 36) = 0x060050E4u;
    *(volatile u32 *)(vbr + 40) = 0x06005110u;

    n = G_0607AF8C;
    G_0607AF8C = (u8)(n + 1);
    *(volatile u32 *)(0x060A6CE8 + (u32)n * 4) = 0x0001030Bu;
}
