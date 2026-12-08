/* ROM 0x06005FD0 */
// @func 0x06005FD0 DECOMPILED
#include "sh2.h"

extern void FUN_060aca88(u32, u32, u32);
extern void FUN_060acce8(u32, u32);
extern void FUN_060ae844(u32, u32);

/* Sends a fixed run of (value, index) pairs through FUN_060acce8, then hands
 * 60 to FUN_060ae844 as a tail call (`jmp @r2`, the `mov.l @r15+,r14` delay
 * slot restoring r14). r6 is zeroed once for FUN_060aca88 only; from the
 * second call on r4/r5 are the only arguments.
 *
 * The six `mov.w` literals are pool words at 0x06006048..0x06006052:
 * 0x2000, 0x0400, 0x0800, 0x1000, 0x0200, 0x4000; the `mov.l` at 0x060060CC
 * is 0x00008000. r5 = 6 in the `jsr` delay slot at 0x06006014 survives into
 * the tail call. */
void FUN_06005fd0(void)
{
    FUN_060aca88(6, 0, 0);
    FUN_060acce8(8, 4);
    FUN_060acce8(4, 5);
    FUN_060acce8(0x2000, 7);
    FUN_060acce8(0x0400, 4);
    FUN_060acce8(0x0800, 4);
    FUN_060acce8(0x1000, 6);
    FUN_060acce8(0x0200, 3);
    FUN_060acce8(0x4000, 4);
    FUN_060acce8(0x8000, 6);
    FUN_060ae844(60, 6);
}
