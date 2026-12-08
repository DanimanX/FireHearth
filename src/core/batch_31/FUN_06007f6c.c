/* ROM 0x06007F6C */
// @func 0x06007F6C DECOMPILED
#include "sh2.h"

extern u32 FUN_06007cf4(u32 word, u8 *rec, u32 mode, s32 idx);
extern void FUN_06055f78(u32 dst, const void *src, u32 len);

/* Converts one record and hands the result to the block transfer routine.
 *   r14 = arg1 (spilled to the frame and reloaded), r6 = arg2 (`mov r5,r6`).
 *   FUN_06007CF4(*(u32 *)rec, rec, mode, rec[15]):
 *       r4 is loaded in the `bsr` delay slot from offset 0, r5 is rec,
 *       r6 is the incoming second argument (FUN_06007CF4 switches on it and
 *       dispatches to FUN_06005308/06005324/0600539A), r7 is the byte at
 *       offset 15.
 *   The result comes back in r0 and is kept in r13.
 *   FUN_06055F78(result + 20, rec + 20, 284): the length is the inline
 *       literal at 0x0600808A (not the second argument, which was already
 *       consumed by the first call); r4 = r13 + 20 and r5 = rec + 20 are
 *       built with `add #20` in the jsr delay slot.
 *   `mov r13,r0` in the return path, so the first call's value is returned. */
u32 FUN_06007f6c(u8 *rec, u32 mode)
{
    u32 r = FUN_06007cf4(*(u32 *)rec, rec, mode, (s32)(s8)rec[15]);

    FUN_06055f78(r + 20, rec + 20, 284);
    return r;
}
