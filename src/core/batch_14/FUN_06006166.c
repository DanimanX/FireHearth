/* ROM 0x06006166 */
// @func 0x06006166 DECOMPILED
#include "sh2.h"

extern u32 FUN_060aeeb0(u32, u32, u32, u32, u32);

/* Thin wrapper around FUN_060aeeb0.
 *   mov.l 0x0000FF3C,r5              -> argument 2 is the pool constant
 *   mov.w r4,@r15 / mov.w r0,@(4,r15) / mov.w r0,@(8,r15)
 *   mov.l r3,@-r15                   -> argument 5 pushed on the stack
 *   mov.w @(8,r15),r0 / mov r0,r7    -> argument 4 (sign-extended word)
 *   mov.w @(4,r15),r0 / mov r0,r6    -> argument 3 (sign-extended word)
 *   jsr with mov #0,r4               -> argument 1 is 0
 * The three incoming arguments are spilled as 16-bit words and reloaded with
 * `mov.w`, so the callee sees them sign-extended from 16 bits. */
u32 FUN_06006166(u32 a, u32 b, u32 c)
{
    return FUN_060aeeb0(0, 0x0000ff3c, (s16)a, (s16)b, (s16)c);
}
