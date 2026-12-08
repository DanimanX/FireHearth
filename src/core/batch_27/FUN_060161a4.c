/* ROM 0x060161A4 */
// @func 0x060161a4 DECOMPILED
#include "sh2.h"

/* Updates the byte flag at 0x0609AB02 from a byte field of the object.
 *
 * The fast path (`bra 0x06016262` with `mov #0,r2` in the delay slot) ORs a
 * zero into 0x0609AB02, i.e. leaves it alone; it is taken when any of
 *   - the word at 0x060A4928 is non-zero,
 *   - FUN_060416be() is non-zero,
 *   - obj[12] is 10, 11, 12, 14, 16 or 17,
 *   - the byte at 0x0609AB00 is non-zero.
 * Otherwise the cold block at 0x0601623C (the literal pool sits in between,
 * so the `bt` jumps over it) computes one bit:
 *   0x060A4818 (halfword) & 0x060BFBC0 (halfword) non-zero  -> bit 0
 *   (word at 0x0609AB14+24 & 0x2000) == 0x2000              -> bit 0
 *   both of the above false                                -> bit 1
 * and ORs it into 0x0609AB02 (`mov.b @r13,r1` / `or r1,r2` / `mov.b r2,@r13`
 * with r13 holding 0x0609AB02 from the prologue).
 *
 * The declared size (0x7E) ends inside the literal pool; the routine really
 * runs to the shared epilogue at 0x06016264. */
#define G_060A4928 (*(volatile u32 *)0x060A4928)
#define G_0609AB00 (*(volatile u8 *)0x0609AB00)
#define G_0609AB02 (*(volatile u8 *)0x0609AB02)
#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060BFBC0 (*(volatile u16 *)0x060BFBC0)

extern s32 FUN_060416be(void);

void FUN_060161a4(u8 *obj)
{
    u8 code = obj[12];
    u8 bit = 0;

    if (G_060A4928 != 0 ||
        FUN_060416be() != 0 ||
        code == 10 || code == 11 || code == 12 ||
        code == 14 || code == 16 || code == 17 ||
        G_0609AB00 != 0) {
        bit = 0;
    } else if ((G_060A4818 & G_060BFBC0) == 0) {
        if ((*(volatile u32 *)(0x0609AB14 + 24) & 0x2000) != 0x2000)
            bit = 1;
    }
    G_0609AB02 |= bit;
}
