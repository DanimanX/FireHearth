/* ROM 0x06016828 */
// @func 0x06016828 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);
extern void FUN_0602c84c(u32, s32, u32);

/* Initialises the sub-object at +0x14 from the descriptor at 0x0605A5B4, sets
 * mode 11 / sub-state 0, clears the word at +0x12 and then tail-calls
 * FUN_0602c84c(3, 2*obj[0xFB] + 0x15, 5).
 *   mov.w 0xFB,r0 / mov.b @(r0,r14),r5 / shll r5 / add #21,r5
 * The byte load sign-extends, hence the s8 read; the pool holds 0xFB because
 * it exceeds the 8-bit immediate range. */
void FUN_06016828(u8 *obj)
{
    s32 n;

    FUN_0600b006(obj + 0x14, 0x0605A5B4);
    *(volatile u8 *)(obj + 0x0c) = 11;
    *(volatile u8 *)(obj + 0x0e) = 0;
    *(volatile u16 *)(obj + 0x12) = 0;
    n = *(volatile s8 *)(obj + 0xfb);
    FUN_0602c84c(3, n * 2 + 0x15, 5);
}
