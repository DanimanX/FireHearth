/* ROM 0x06030D8A */
// @func 0x06030D8A DECOMPILED
#include "sh2.h"

/* Builds an 8-byte descriptor on the stack and hands it to the draw helper
 * FUN_060B0514 together with three constants.
 *
 *   mov.l 0x06030DC8,r3 = 0x0000FFFF  -> r7, and also the last pushed word
 *   mov.w 0x06030DC4,r4 = 0x03BF      -> argument 1
 *   mov.w 0x06030DC2,r6 = 0x0080      -> argument 3
 *   mov #0,r5 (rts-delay-style, set in the jsr delay slot)  -> argument 2
 * The stack block (`add #-8,r15`) is filled as
 *   mov.w r6,@r15        -> [S+0] = (u16) arg3
 *   mov.w r0,@(4,r15)    -> [S+4] = (u16) arg1   (r0 = r4 at that point)
 *   mov.w r0,@(6,r15)    -> [S+6] = (u16) arg2   (r0 = r5 at that point)
 * Then, with pool 0x06030DCC = 0x060A48EC:
 *   push 0x0000FFFF                       -> argument 7
 *   `mov r15,r2 / add #8,r2` = S+4        -> argument 6, the descriptor tail
 *   `mov.w @(8,r15),r0` re-reads [S+0] and adds `mov.w @r0,r2` (the word at
 *   0x060A48EC, sign extended)             -> argument 5
 * and finally pool 0x06030DD0 = 0x060B0514 is called. `add #20,r15` drops
 * the three pushed words and the block again; r0 is never read. */
extern void FUN_060b0514(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                         u32 a7);

void FUN_06030d8a(u32 a1, u32 a2, u32 a3)
{
    u16 block[4];

    block[0] = (u16)a3;
    block[2] = (u16)a1;
    block[3] = (u16)a2;
    FUN_060b0514(0x03BFu, 0, 0x0080u, 0x0000FFFFu,
                 (u32)((s32)(s16)block[0] + (s32)*(volatile s16 *)0x060A48EC),
                 (u32)(block + 2), 0x0000FFFFu);
}
