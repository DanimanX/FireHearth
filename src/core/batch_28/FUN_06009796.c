/* ROM 0x06009796 */
// @func 0x06009796 DECOMPILED
#include "sh2.h"

/* Allocates 4*count bytes with FUN_06006664(4*count, 2), fills the block with
 * FUN_06006952(first_arg, block, 4*count) and tail-calls FUN_06006706(block)
 * with a `jmp @r2` (the `mov.l @r15+,r14` in its delay slot is the frame pop),
 * so the callee's r0 is our return value.  A failed allocation reports
 * through FUN_06042e00 + FUN_06042e04 and then continues with a null block.
 * r13 holds 4*count (shll2 of the second argument) across both calls. */
extern void *FUN_06006664(u32 size, u32 mode);
extern void  FUN_06042e00(u32 message);
extern void  FUN_06042e04(void);
extern void  FUN_06006952(u32 first, void *block, u32 size);
extern u32   FUN_06006706(void *block);

u32 FUN_06009796(u32 first, u32 count)
{
    u32   size = count * 4;
    void *block;

    block = FUN_06006664(size, 2);
    if (block == 0) {
        FUN_06042e00(0x060A7710);
        FUN_06042e04();
    }

    FUN_06006952(first, block, size);
    return FUN_06006706(block);
}
