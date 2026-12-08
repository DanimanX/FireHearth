/* ROM 0x0603C22C */
// @func 0x0603c22c DECOMPILED
#include "sh2.h"

/* Halfword counter in work RAM (signed compare in the original). */
#define G_060A4D64 (*(volatile s16 *)0x060A4D64)
/* Halfword request cell in work RAM. */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)

extern void FUN_0602c84c(u32, u32);

/* Once the counter reaches 8, request 25 and tail-call FUN_0602c84c(0, 0);
 * before that the counter just advances by 16. */
void FUN_0603c22c(void)
{
    if (G_060A4D64 >= 8) {
        G_060A4CF4 = 25;
        FUN_0602c84c(0, 0);
        return;
    }
    G_060A4D64 = (s16)(G_060A4D64 + 16);
}
