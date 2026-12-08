/* ROM 0x0603F15C */
// @func 0x0603F15C DECOMPILED
#include "sh2.h"

extern void FUN_060a9a4a(u32 dst, u32 src);

/* Adds up the first n entries of the u32 length table at 0x002C3220 and
 * tail-calls FUN_060a9a4a with (0x06074888's value, 0x002C3244 + sum), i.e.
 * with the address of the record that the summed lengths point at.
 *   exts.w r4,r0 (n) / cmp/pl -> skip the loop when n <= 0
 *   jmp @FUN_060a9a4a ; mov.l @r2,r4 (r2 = 0x06074888) */
void FUN_0603f15c(s16 n)
{
    const u32 *len = (const u32 *)0x002C3220;
    u32 sum = 0;
    s32 i;

    for (i = 0; i < n; i++)
        sum += len[i];

    FUN_060a9a4a(*(volatile u32 *)0x06074888, 0x002C3244 + sum);
}
