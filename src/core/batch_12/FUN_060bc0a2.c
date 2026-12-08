/* ROM 0x060BC0A2 */
// @func 0x060BC0A2 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bc48e(void);

/* Takes the handle returned by FUN_060bc48e (a negative value is an error
 * code) and stores it in the 32-bit field at +0x1C of the caller's object.
 *   jsr FUN_060bc48e ; mov.l r4,@r15   (obj is spilled across the call)
 *   cmp/pz r4 ; bt 0x060BC0CC          (success path, past the pool)
 *   ... 0x060BC0CC: mov.l @r15,r3 ; mov.l r4,@(28,r3) ; mov #1,r0
 * Symbol size 0x26 stops at the literal pool (0x060BC0C8); the success
 * block at 0x060BC0CC..0x060BC0D8 continues it.
 * The original keeps obj in a stack slot across the call (mov.l r4,@r15 /
 * mov.l @r15,r3); the volatile local reproduces that without changing the
 * meaning. */
u32 FUN_060bc0a2(u32 arg)
{
    volatile u32 obj = arg;
    s32 handle = FUN_060bc48e();

    if (handle < 0)
        return 0;
    *(volatile u32 *)(obj + 0x1c) = (u32)handle;
    return 1;
}
