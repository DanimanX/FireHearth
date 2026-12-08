/* ROM 0x0603D7AC */
// @func 0x0603D7AC DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u32 a0, u32 a1, s32 a2);

#define G_06074898 (*(volatile s16 *)0x06074898)
#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)

/* While the low nibble of 0x060A4D0A is clear, the word at 0x06074898 is
 * toggled between 1 and 0 (period of a blink/animation flag). The two
 * incoming registers are forwarded untouched as FUN_0603bdbc's first two
 * arguments, with the toggled word + 51 as the third (a tail call). */
void FUN_0603d7ac(u32 a0, u32 a1)
{
    if ((G_060A4D0A & 0x0F) == 0) {
        if (G_06074898 == 0)
            G_06074898 = 1;
        else
            G_06074898 = 0;
    }
    FUN_0603bdbc(a0, a1, G_06074898 + 51);
}
