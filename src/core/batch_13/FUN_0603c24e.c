/* ROM 0x0603C24E */
// @func 0x0603C24E DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b);

#define G_060A4D64 (*(volatile s16 *)0x060A4D64)
#define G_060A4CF4 (*(volatile s16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile s16 *)0x060A4CF6)

/* Decrements a signed counter by 16 per call until it reaches the inline
 * literal 0xFF38 (-200); then latches two state words and tail-jumps to
 * FUN_0602c84c(0, 1). */
void FUN_0603c24e(void)
{
    if (G_060A4D64 > -200) {
        G_060A4D64 -= 16;
        return;
    }
    G_060A4CF4 = 23;
    G_060A4CF6 = 4;
    FUN_0602c84c(0, 1);
}
