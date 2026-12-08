/* ROM 0x0600AE10 */
// @func 0x0600AE10 DECOMPILED
#include "sh2.h"

/* 0x06000344 / 0x06000300 hold entry vectors (function pointers) in High
 * Work RAM; the routines behind them are not part of this image's symbol
 * table. 0x0600AE3C and 0x0600AE3E are inline literals: 0x2000 and 0xDFFF
 * (sign-extended to -0x2001 by `mov.w`). */
#define G_06000344 (*(volatile u32 *)0x06000344)
#define G_06000300 (*(volatile u32 *)0x06000300)
#define G_0609AA88 (*(volatile u32 *)0x0609AA88)

void FUN_0600ae10(void)
{
    ((void (*)(s32, s32))G_06000344)(-1, 0x2000);
    ((void (*)(s32, u32))G_06000300)(77, G_0609AA88);
    G_0609AA88 = 0;
    /* tail call */
    ((void (*)(s32, s32))G_06000344)(-0x2001, 0);
}
