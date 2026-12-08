/* ROM 0x06026DAC */
// @func 0x06026DAC DECOMPILED
#include "sh2.h"

/* Running byte/long counter in work RAM: advanced by arg 3, then the
 * routine tail-jumps to FUN_06006952 with r4/r5/r6 still live. */
#define G_0609BF70 (*(volatile u32 *)0x0609BF70)

extern u32 FUN_06006952(u32 a0, u32 a1, u32 a2);

void FUN_06026dac(u32 a0, u32 a1, u32 a2)
{
    if (a2 != 0) {
        G_0609BF70 += a2;   /* the store lives in the jmp delay slot */
        FUN_06006952(a0, a1, a2);
    }
}
