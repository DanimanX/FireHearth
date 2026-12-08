/* ROM 0x06026ECA */
// @func 0x06026ECA DECOMPILED
#include "sh2.h"

/* Runs FUN_06026dac with step 1 for each unit by which the running counter
 * (0x0609BF74 + arg2 - 0x0609BF70) exceeds zero.  A negative counter hangs the
 * ROM.
 *
 * Evidence:
 *   frame: `add #-8,r15`, `mov.l r4,@(4,r15)` saves arg1, and r15 itself is
 *   handed to FUN_06026dac as r5, i.e. a 4-byte scratch local.
 *   pool 0x06026FE8 = 0x0609BF74 is added to arg2 (`add r3,r5`), pool
 *   0x06026FE4 = 0x0609BF70 is subtracted; r14 holds the difference.
 *   `cmp/pz r14` / `bt` skips the trap; the negative path is `bra 0x6026EE4`
 *   whose target is the `bra` itself - a deliberate infinite loop.
 *   `cmp/pl r14` / `bt/s 0x6026EE8` with `add #-1,r14` in the delay slot is
 *   the loop test; the body is `mov.l @(4,r15),r4` / `mov r15,r5` /
 *   `bsr 0x6026DAC` / `mov #1,r6`, i.e. FUN_06026dac(arg1, &scratch, 1). */
extern void FUN_06026dac(u32 a, void *p, u32 n);

#define G_0609BF74 (*(volatile u32 *)0x0609BF74)
#define G_0609BF70 (*(volatile u32 *)0x0609BF70)

void FUN_06026eca(u32 a1, u32 a2)
{
    u32 scratch;
    s32 count;

    count = (s32)(a2 + G_0609BF74);
    count = (s32)((u32)count - G_0609BF70);

    if (count < 0) {
        for (;;)
            ;   /* bra 0x6026EE4 -> itself */
    }

    while (count > 0) {
        count--;
        FUN_06026dac(a1, &scratch, 1);
    }
}
