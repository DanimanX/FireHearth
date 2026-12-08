/* ROM 0x0601E0C2 */
// @func 0x0601E0C2 DECOMPILED
#include "sh2.h"

/* Feeds a 16-byte block describing the currently selected object to three
 * FUN_0601afd6 calls.  Three gates, all "return if zero":
 *   *(u8 *)0x060BFBB8, *(u8 *)0x060BFBB9, *(u32 *)0x060A4928
 *
 *   FUN_0601b10c(buf, *(u16 *)*(u32 *)0x060A4928, 16);   -- r5 = word at the
 *                                                         object pointer,
 *                                                         r6 = 16, r4 = frame
 *   FUN_0601afd6(24, 24, buf[2]);   -- `mov.l @(8,r14),r6`, r4 = 24 in the
 *   FUN_0601afd6(32, 24, buf[1]);   -- `jsr` delay slot, r5 = 24 set before
 *   FUN_0601afd6(40, 24, buf[0]);
 *
 * The frame is 32 bytes and only its first three words are read back, so the
 * local is declared as eight words. */
extern void FUN_0601b10c(void *buf, u32 value, u32 count);
extern void FUN_0601afd6(u32 a, u32 b, u32 c);

#define G_060BFBB8 (*(volatile u8 *)0x060BFBB8)
#define G_060BFBB9 (*(volatile u8 *)0x060BFBB9)
#define G_060A4928 (*(volatile u32 *)0x060A4928)

void FUN_0601e0c2(void)
{
    u32 buf[8];

    if (G_060BFBB8 == 0)
        return;
    if (G_060BFBB9 == 0)
        return;
    if (G_060A4928 == 0)
        return;
    FUN_0601b10c(buf, *(volatile u16 *)G_060A4928, 16);
    FUN_0601afd6(24, 24, buf[2]);
    FUN_0601afd6(32, 24, buf[1]);
    FUN_0601afd6(40, 24, buf[0]);
}
