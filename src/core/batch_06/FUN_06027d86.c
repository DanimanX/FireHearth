/* ROM 0x06027D86 */
// @func 0x06027D86 DECOMPILED
#include "sh2.h"

/* Row-major grid: row stride 52 (0x34), computed with `muls.w` and then
 * truncated to 16 bits (`exts.w r0,r0`); both operands are sign-extended
 * shorts and the byte result is zero-extended by `mov.b`. */
#define TBL_06068B38_AT(i) (*(volatile u8 *)(0x06068B38u + (u32)(i)))

u32 FUN_06027d86(s32 a0, s32 a1)
{
    s32 off = (s32)(s16)((s16)a0 * 52) + (s32)(s16)a1;

    return TBL_06068B38_AT(off);
}
