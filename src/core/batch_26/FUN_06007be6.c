/* ROM 0x06007BE6 */
// @func 0x06007BE6 DECOMPILED
#include "sh2.h"

/* Display-mode switch.  The argument is stored to 0x060908B8 first (the store
 * is in the `bf/s` delay slot, so it happens on both paths) and the routine
 * then splits in two:
 *
 *   mode != 0 : FUN_060ad0d8(6, 0) then four FUN_060ad1c8(colour, shift)
 *               pairs built from the inline halves at 0x06007C1E (0x0100),
 *               0x06007C1A (0x0200), 0x06007C20 (0x0400) and 0x06007C1C
 *               (0x0800) with shifts 0, 8, 16, 24.
 *   mode == 0 : three "unlock, read-modify-write" steps on the VDP2 register
 *               pair: bit 7 of the byte at 0x060C3568 is set before each
 *               access (the VDP2 write-protect release used elsewhere in this
 *               batch, cf. FUN_0602a14c), and the halfword at 0x060C352C is
 *               then (v & 0xFEFF) | 0x0100, (v & 0xFFBF) | 0x0040, and the
 *               halfword at 0x060C3528 becomes (v & 0x0FFF) | 0x3000.
 *
 * Both paths rejoin at 0x06007C96 (pop pr, rts), so the result is void.
 *
 * NOTE: symbols.txt gives this function 0x72 bytes, which stops inside its own
 * literal pool (0x06007C18-0x06007C58).  The real extent is 0x06007BE6 to
 * 0x06007C9A: the `bf/s` at 0x06007BEE targets 0x06007C5C and the `bra` at
 * 0x06007C14 targets 0x06007C96, both past the declared end. */
extern void FUN_060ad0d8(u32 a, u32 b);
extern void FUN_060ad1c8(u32 a, u32 b);

#define G_060908B8 (*(volatile u32 *)0x060908B8)
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3528 (*(volatile u16 *)0x060C3528)
#define G_060C352C (*(volatile u16 *)(0x060C3528 + 12))

void FUN_06007be6(u32 mode)
{
    u16 v;

    G_060908B8 = mode;
    if (mode != 0) {
        FUN_060ad0d8(6, 0);
        FUN_060ad1c8(0x0100, 0);
        FUN_060ad1c8(0x0200, 8);
        FUN_060ad1c8(0x0400, 16);
        FUN_060ad1c8(0x0800, 24);
        return;
    }
    G_060C3568 |= 0x80;
    v = G_060C352C;
    G_060C352C = (v & 0xFEFF) | 0x0100;
    G_060C3568 |= 0x80;
    v = G_060C352C;
    G_060C352C = (v & 0xFFBF) | 0x0040;
    G_060C3568 |= 0x80;
    v = G_060C3528;
    G_060C3528 = (v & 0x0FFF) | 0x3000;
}
