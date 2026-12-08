/* ROM 0x0603BDBC */
// @func 0x0603BDBC DECOMPILED
#include "sh2.h"

/* Same shape as FUN_06030D8A: builds an 8-byte descriptor on the stack and
 * calls the draw helper FUN_060B0514 with three constants.
 *
 *   mov.l 0x0603BEF4,r3 = 0x0000FFFF  -> r7 and the last pushed word
 *   mov.w 0x0603BEF0,r4 = 0x03BF      -> argument 1
 *   mov.w 0x0603BEEE,r6 = 0x0080      -> argument 3
 *   mov #0,r5 in the jsr delay slot   -> argument 2
 * Block layout (base S after `add #-8,r15`):
 *   mov.w r6,@r15      -> [S+0] = (u16) arg3
 *   mov.w r0,@(4,r15)  -> [S+4] = (u16) arg1  (r0 = r4, from `mov r4,r0`)
 *   mov.w r0,@(6,r15)  -> [S+6] = (u16) arg2  (r0 = r5, from `mov r5,r0`)
 * Stack arguments, pushed with pool 0x0603BEF8 = 0x060A4CC8:
 *   mov.l r3,@-r15                       -> argument 7 = 0x0000FFFF
 *   mov r15,r2 / add #8,r2 = S+4         -> argument 6 = &block[2]
 *   mov.w @(8,r15),r0 + mov.w @r0,r2     -> argument 5 = block[0] + the
 *        word at 0x060A4CC8 (both sign extended by `mov.w`)
 * then pool 0x0603BEFC = 0x060B0514 is called; `add #20,r15` releases the
 * arguments and the block, and `add #-8,r15`'s 8 bytes. r0 is not read. */
extern void FUN_060b0514(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                         u32 a7);

void FUN_0603bdbc(u32 a1, u32 a2, u32 a3)
{
    u16 block[4];

    block[0] = (u16)a3;
    block[2] = (u16)a1;
    block[3] = (u16)a2;
    FUN_060b0514(0x03BFu, 0, 0x0080u, 0x0000FFFFu,
                 (u32)((s32)(s16)block[0] + (s32)*(volatile s16 *)0x060A4CC8),
                 (u32)(block + 2), 0x0000FFFFu);
}
