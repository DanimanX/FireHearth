/* ROM 0x060AFB14 */
// @func 0x060AFB14 DECOMPILED
#include "sh2.h"

/* Publishes one 16-bit selector into the shared parameter block in high work
 * RAM and primes the record it points at. Every address below is a pool
 * literal of the listing; the routine is a straight sequence of 32-bit
 * stores, so it takes only the 16-bit selector (`extu.w r4,r4` at entry).
 *
 *   0x060C3BDC = 1
 *   0x060C3C14 ^= 1                         (`mov.l @r6,r2 / xor r5,r2`)
 *   0x060C3BEC = 4
 *   0x060C3BF4 = (u16) arg
 *   0x060C3BF8 = 0
 *   0x060C3C04 = 0x060C3BFC
 *   0x060C3BF0 = 0x060C3BEC                  (`mov.l @r5,r1` reads back 4)
 *   tbl = 0x060C3C38 + 16 * 0x060C3C14       (`shll2` twice on the re-read
 *                                              toggle)
 *   0x060C3C08 = tbl[0]                      (`mov.l @r4,r3`)
 *   0x060C3C0C = *(u16 *)(tbl + 4)           (`mov.w @(4,r4),r0`)
 *   0x060C3C64 = *(u16 *)(tbl + 12)          (`mov.w @(12,r4),r0`)
 *   p = *(u32 *)0x060C3C08 + 128             (word 0x060AFB8E = 0x0080)
 *   0x060C3C60 = p
 *   *(u16 *)p = 0x4000                       (word 0x060AFB90)
 *   0x060C3C60 = 0x060C3C60 + 32
 *   0x060C3BEC = 0x060C3BEC + 1              (4 -> 5)
 *   0x060C4668 = 0
 *   0x060C466C = 0x060C3BEC                  (re-read, now 5)
 *   0x060C4670 = 0x060C3C66                  (store in the `rts` delay slot;
 *                                            r1 still holds 0x060C3C66)
 * r0 is never used as a result. */
void FUN_060afb14(u32 sel)
{
    u32 v = sel & 0xFFFFu;
    u32 *tbl;
    u32 p;

    *(volatile u32 *)0x060C3BDCu = 1;
    *(volatile u32 *)0x060C3C14u = *(volatile u32 *)0x060C3C14u ^ 1u;
    *(volatile u32 *)0x060C3BECu = 4;
    *(volatile u32 *)0x060C3BF4u = v;
    *(volatile u32 *)0x060C3BF8u = 0;
    *(volatile u32 *)0x060C3C04u = *(volatile u32 *)0x060C3BFCu;
    *(volatile u32 *)0x060C3BF0u = *(volatile u32 *)0x060C3BECu;

    tbl = (u32 *)(0x060C3C38u + *(volatile u32 *)0x060C3C14u * 16u);
    *(volatile u32 *)0x060C3C08u = tbl[0];
    *(volatile u16 *)0x060C3C0Cu = *(volatile u16 *)((u8 *)tbl + 4);
    *(volatile u16 *)0x060C3C64u = *(volatile u16 *)((u8 *)tbl + 12);

    p = *(volatile u32 *)0x060C3C08u + 128u;
    *(volatile u32 *)0x060C3C60u = p;
    *(volatile u16 *)p = 0x4000;
    *(volatile u32 *)0x060C3C60u = *(volatile u32 *)0x060C3C60u + 32u;

    *(volatile u32 *)0x060C3BECu = *(volatile u32 *)0x060C3BECu + 1u;
    *(volatile u32 *)0x060C4668u = 0;
    *(volatile u32 *)0x060C466Cu = *(volatile u32 *)0x060C3BECu;
    *(volatile u32 *)0x060C4670u = 0x060C3C66u;
}
