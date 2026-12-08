/* ROM 0x0602345A */
// @func 0x0602345A DECOMPILED
#include "sh2.h"

/* Scrubs one 512-byte record: opens it with FUN_0600b07c(record, 8, 0, 0, 0)
 * (the fifth argument is the word pushed before the call), then
 *   byte  +142 = 48, byte +133 = 0,
 *   half  +108 clears bits 0, 1, 4, 2, 6, 7 (0xFFFE, 0xFFFD, 0xFFEF,
 *        0xFFFB, 0xFFBF, 0xFF7F, each as its own read-modify-write),
 *   byte  +64 = 0, byte +4 = 1.
 * r0 still holds the constant 1 from the last store when the routine
 * returns, but it is only the store value here (mov #1,r0 / mov.b r0,@),
 * so the function is declared void. */
extern void FUN_0600b07c(u8 *record, u32 a, u32 b, u32 c, u32 d);

void FUN_0602345a(u8 *record)
{
    FUN_0600b07c(record, 8, 0, 0, 0);

    *(u8 *)(record + 142) = 48;
    *(u8 *)(record + 133) = 0;

    *(volatile u16 *)(record + 108) &= 0xFFFE;
    *(volatile u16 *)(record + 108) &= 0xFFFD;
    *(volatile u16 *)(record + 108) &= 0xFFEF;
    *(volatile u16 *)(record + 108) &= 0xFFFB;
    *(volatile u16 *)(record + 108) &= 0xFFBF;
    *(volatile u16 *)(record + 108) &= 0xFF7F;

    *(u8 *)(record + 64) = 0;
    *(u8 *)(record + 4) = 1;
}
