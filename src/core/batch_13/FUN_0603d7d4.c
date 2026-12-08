/* ROM 0x0603D7D4 */
// @func 0x0603D7D4 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u32 a0, u32 a1, s32 a2);

#define G_0607489A (*(volatile s16 *)0x0607489A)
#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)

/* Same shape as FUN_0603d7ac (see there), one word further along: the
 * toggled flag is 0x0607489A and the third argument is that word + 53. */
void FUN_0603d7d4(u32 a0, u32 a1)
{
    if ((G_060A4D0A & 0x0F) == 0) {
        if (G_0607489A == 0)
            G_0607489A = 1;
        else
            G_0607489A = 0;
    }
    FUN_0603bdbc(a0, a1, G_0607489A + 53);
}
