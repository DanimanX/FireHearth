/* ROM 0x06030E6E */
// @func 0x06030E6E DECOMPILED
#include "sh2.h"

extern void FUN_06030ea2(void);

/* Snapshot update: FUN_06030ea2 copies the three {word,word} pairs at
 * 0x060A48E4 / 0x060A48E0 / 0x060A48E8 (High Work RAM) into the shadow at
 * 0x060A49A0..0x060A49AA and stores 0 / 2 at 0x060A499C / 0x060A499E, after
 * which this routine sets the 16-bit state word at 0x060A49AC to 1. The store
 * runs in the delay slot of `rts`. What the state word means is unknown, but
 * the value is literal and the same slot is written with 3 by FUN_06030e88. */
#define G_060A49AC (*(volatile u16 *)0x060A49AC)

void FUN_06030e6e(void)
{
    FUN_06030ea2();
    G_060A49AC = 1;
}
