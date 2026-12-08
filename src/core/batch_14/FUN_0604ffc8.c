/* ROM 0x0604FFC8 */
// @func 0x0604FFC8 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);
extern void FUN_0600cfd4(u8 *, u32, s32, s32);

/* Initialiser: mode 3, sub-object at +0x14 set up from the descriptor at
 * 0x06082458, then FUN_0600cfd4(obj, 0x00013333, 1, 0) (r5 = pool word
 * 0x00013333, r6 = 1, r7 = 0) and the 16-bit countdown at +0xEC is armed with
 * 60 (mov.w 0xEC,r0 / mov #60,r3 / mov.w r3,@(r0,r14)). */
void FUN_0604ffc8(u8 *obj)
{
    *(volatile u8 *)(obj + 0x0c) = 3;
    FUN_0600b006(obj + 0x14, 0x06082458);
    FUN_0600cfd4(obj, 0x00013333, 1, 0);
    *(volatile u16 *)(obj + 0xec) = 60;
}
