/* ROM 0x0602792A */
// @func 0x0602792A DECOMPILED
#include "sh2.h"

/* Clears bit 15 of a run of halfwords in a halfword buffer.
 *
 *   0x06027930  r3 = 0x060A7DA4; the four words at r3..r3+12 are copied to a
 *               16-byte frame local (0x06027932-0x06027944).  Nothing reads
 *               that copy afterwards; it is kept because the stores are in
 *               the listing (a dead local struct copy in the original).
 *   0x06027946  r14 = *(u32 *)0x0609C124 (pool 0x060279D4)
 *   0x06027948  r2  = 0x0609C218, r1 = 0x06069BB8
 *   0x06027950  r5  = *(u16 *)0x0609C218, zero-extended, then `shll8`/`shll`
 *                   => count * 0x400, plus *(u32 *)0x06069BB8; r6 = r14 - 16
 *   0x0602795A  bsr FUN_06026dac (argument 1 is the caller's r4)
 *   0x0602795E.. the same base is recomputed, `shlr r14` halves the count,
 *               and the loop clears the top bit of each halfword:
 *                   for (n = (r14) >> 1; n != 0; n--) { *p &= 0x7FFF; p++; }
 *               (`bra` into the test at 0x0602797C, `shlr r14` in its delay
 *               slot; the decrement is in the `bf/s` delay slot).
 *
 * The existing declaration of FUN_06026dac in src/core/batch_17/FUN_060281c6.c
 * (`void FUN_06026dac(u32 a, void *p, u32 n)`) matches the r4/r5/r6 use here. */
extern void FUN_06026dac(u32 a, u16 *p, u32 n);

#define G_0609C124 (*(volatile u32 *)0x0609C124)
#define G_0609C218 (*(volatile u16 *)0x0609C218)
#define G_06069BB8 (*(volatile u32 *)0x06069BB8)
#define G_060A7DA4 0x060A7DA4u

void FUN_0602792a(u32 a)
{
    volatile u32 copy[4];
    u32 n;
    u16 *p;

    copy[0] = *(volatile u32 *)(G_060A7DA4 + 0);
    copy[1] = *(volatile u32 *)(G_060A7DA4 + 4);
    copy[2] = *(volatile u32 *)(G_060A7DA4 + 8);
    copy[3] = *(volatile u32 *)(G_060A7DA4 + 12);
    n = G_0609C124 - 16;
    FUN_06026dac(a, (u16 *)(G_06069BB8 + ((u32)G_0609C218 << 10)), n);
    p = (u16 *)(G_06069BB8 + ((u32)G_0609C218 << 10));
    n >>= 1;
    for (; n != 0; n--) {
        *p &= 0x7FFF;
        p++;
    }
}
