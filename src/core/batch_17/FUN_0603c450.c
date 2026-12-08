/* ROM 0x0603C450 */
// @func 0x0603C450 DECOMPILED
#include "sh2.h"

extern void FUN_06041938(u32, u32);

/* Copies the six bytes at 0x060A9458 to the stack slot at sp+4, stores the
 * word argument at sp+0 (twelve-byte frame), then indexes that copied block
 * with the word argument and passes the selected byte (zero-extended by the
 * `extu.b` in the delay slot) to FUN_06041938 with selector 6. The index is
 * sign-extended by `mov.w @r15,r5` before the `add`. */
void FUN_0603c450(u32 a)
{
    u8 tmp[12];
    const volatile u8 *src = (const volatile u8 *)0x060A9458;
    s16 idx;
    s32 i;

    idx = (s16)(u16)a;
    *(vu16 *)tmp = (u16)a;
    for (i = 0; i < 6; i++)
        tmp[4 + i] = src[i];

    FUN_06041938(6, (u32)(u8)tmp[4 + idx]);
}
