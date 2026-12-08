/* ROM 0x060AF670 */
// @func 0x060AF670 DECOMPILED
#include "sh2.h"

/* Jump thunk: load the address of FUN_060af2b8 into r3 and `jmp @r3`. Nothing
 * touches r4-r7 or the stack, so the arguments and the return value pass
 * straight through without any conversion - the parameters are therefore
 * declared as full 32-bit words, which is exactly what the machine forwards.
 *
 * The callee itself (work/decomp/060af2b8_FUN_060af2b8.c) documents its
 * parameters as u16 / u16 / s16 and re-derives the bit width internally
 * (`param_1 & 7`, `if (7 < param_2)`, `if (param_3 == 1)`), so declaring the
 * register width here does not change what any caller can rely on. */
extern void FUN_060af2b8(u32 mode, u32 index, s32 enable);

void thunk_thunk_FUN_060af2b8(u32 mode, u32 index, s32 enable)
{
    FUN_060af2b8(mode, index, enable);
}
