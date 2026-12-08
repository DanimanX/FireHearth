/* ROM 0x060BB0F8 */
// @func 0x060BB0F8 DECOMPILED
#include "sh2.h"

extern void FUN_060bb2f0(u32, u32 *, u32 *);

/* Strided dword copy used by the dispatch table (`caseD_20` in symbols.txt).
 *   r4 = destination, r5 = destination stride in dwords, r6 = source,
 *   r7 = source stride in dwords, fifth argument (`mov.l @(8,r15)`, the frame
 *   after the two pushes) = byte count.
 *   dst == 0                      -> `bra 0x060BB13A` straight to the epilogue
 *                                    (r0 untouched, so nothing is returned).
 *   count = arg5 >> 2 (`shlr2`)
 *   the loop at 0x060BB11C is: r3 = *r13; r4 += 1 (the index); *r14 = r3;
 *   r14 += r0 (r0 = r5 * 4); `cmp/hs` against the count; `bf/s` back with
 *   `add r5,r13` (r5 = r7 * 4) in the delay slot.  r14 starts at r4 (the
 *   `bf/s` delay slot copies it) and is the destination cursor.
 *   After the loop r4 = arg5 & 3 and the tail is
 *   `bra 0x060BB2F0` = FUN_060bb2f0(remaining bytes, dst cursor, src cursor),
 *   with `mov r14,r5` / `mov r13,r6` / `mov.l @(8,r15),r0` / `and #3,r0`. */
void caseD_20(u32 *dst, u32 dstride, u32 *src, u32 srcstride, u32 n)
{
    u32 count;
    u32 i;

    if (dst == 0)
        return;

    count = n >> 2;
    for (i = 0; i < count; i++) {
        *dst = *src;
        dst = (u32 *)((u32)dst + dstride * 4);
        src = (u32 *)((u32)src + srcstride * 4);
    }

    FUN_060bb2f0(n & 3, dst, src);
}
