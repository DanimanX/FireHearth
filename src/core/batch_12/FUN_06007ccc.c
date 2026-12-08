/* ROM 0x06007CCC */
// @func 0x06007CCC DECOMPILED
#include "sh2.h"

extern u32 FUN_06007cf4(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void FUN_06055fbc(u32 dst, u32 val, u32 n);

/* Builds a record by calling FUN_06007cf4 with (param_1, 0, 0, param_2,
 * param_2) - the last argument is the stack argument, stored by
 * `mov.l r5,@r15` before the call - then fills
 * (record + 0x14)[0 .. 0x11B] with 0 (mov.w 0x06007DDA -> 0x11C) and
 * returns the record pointer. */
u32 FUN_06007ccc(u32 a, u32 b)
{
    u32 rec = FUN_06007cf4(a, 0, 0, b, b);

    FUN_06055fbc(rec + 0x14, 0, 284);
    return rec;
}
