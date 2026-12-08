/* ROM 0x0604010A */
// @func 0x0604010A DECOMPILED
#include "sh2.h"

/* Drains a 16-bit byte count into a byte stream:
 *
 *   n = *(u16 *)(p + 28);                 (`mov.w @(28,r4)` then `mov r0,r6`
 *                                          in the `bra` delay slot; the `bra`
 *                                          jumps to the test, so a zero count
 *                                          copies nothing)
 *   src = p + 35;                         (`add #35,r7`)
 *   while (n != 0) {
 *       n--;                              (`add #-1,r6`)
 *       dst = *(u8 **)0x060A6958;         (`mov.l @r5,r2`, pool 0x060A6958)
 *       *(u8 **)0x060A6958 = dst + 1;     (`add #1,r2` / `mov.l r2,@r5`)
 *       *dst = *src++;                    (`add #-1,r2` then `mov.b @r7+,r3`
 *                                          and `mov.b r3,@r2`)
 *   }
 *   *(u16 *)(p + 28) = 0;                 (`mov #0,r5` / `mov r5,r0`)
 *   *(u16 *)(p + 20) = 0;
 *   *(u16 *)(p + 22) = 0;
 *   if (*(u8 *)(p + 34) == 0)             (`mov #34,r0` / `mov.b @(r0,r4)`)
 *       FUN_06005b24();                   (`jmp` tail call; the callee resets
 *                                          r4 immediately, so the leftover
 *                                          p in r4 is not an argument)
 * Nothing is returned. */
#define G_060A6958 (*(volatile u32 *)0x060A6958)

extern void FUN_06005b24(void);

void FUN_0604010a(u8 *p)
{
    s32 n = *(volatile u16 *)(p + 28);
    u8 *src = p + 35;

    while (n != 0) {
        u8 *dst;

        n--;
        dst = (u8 *)G_060A6958;
        G_060A6958 = (u32)(dst + 1);
        *dst = *src;
        src++;
    }

    *(volatile u16 *)(p + 28) = 0;
    *(volatile u16 *)(p + 20) = 0;
    *(volatile u16 *)(p + 22) = 0;

    if (*(volatile u8 *)(p + 34) == 0)
        FUN_06005b24();
}
