/* ROM 0x060165B4 */
// @func 0x060165B4 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);
extern void FUN_0602c84c(u32, s32, u32);

/* Two fixed-point fields, a sub-object init and a tail call:
 *   mov.w 0xCCCD,r3 / mov.l r3,@(60,r14) -> +0x3C = 0xCCCD sign-extended
 *   mov.l 0x00038000,r2 / mov.l r2,@(48,r14) -> +0x30 = 0x00038000
 *   FUN_0600b006(obj+0x14, 0x0605A4A4)
 *   mov #4,r0 / mov.b r0,@(12,r14) ; mov #0 / mov.b r0,@(14,r14)
 *   jmp FUN_0602c84c with r4 = 0, r5 = 15, r6 = 5
 * 0x3C reads as 0.8 and 0x30 as 3.5 in 16.16, i.e. per-frame physics
 * constants, but the semantics are inferred from the values only. */
void FUN_060165b4(u8 *obj)
{
    *(volatile u32 *)(obj + 0x3c) = 0xffffcccd;
    *(volatile u32 *)(obj + 0x30) = 0x00038000;
    FUN_0600b006(obj + 0x14, 0x0605A4A4);
    *(volatile u8 *)(obj + 0x0c) = 4;
    *(volatile u8 *)(obj + 0x0e) = 0;
    FUN_0602c84c(0, 15, 5);
}
