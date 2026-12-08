/* ROM 0x060B80C8 */
// @func 0x060B80C8 DECOMPILED
#include "sh2.h"

/* Feeds the object's buffer window with `a + b` bytes and then opens a new
 * window starting at the object's current write position.
 *
 * Evidence:
 *   `mov.l @r4,r4` dereferences arg1, so arg1 is a pointer to the object
 *   pointer; r11 = r6 and r12 = r5.
 *   `r14 = obj + 52` and the used/limit pair is read from r14+88 and r14+92,
 *   i.e. obj+140 and obj+144.
 *   The test is `cmp/hi r2,r3` on `a + b` (unsigned): when `a + b` is greater
 *   than the limit the routine returns without doing anything.
 *   Otherwise pool 0x060B8118 = 0x060BFAA4 is tail-called (`jmp @r3`, r14
 *   restored in the delay slot) with r4 = the limit (obj+144), r5 = the base
 *   (obj+140) and r6 = `((a + b) - limit + 3) >> 2` (`sub`, `add #3`,
 *   `shlr2`).
 *   On the early-out path r0 still holds the `mov #92,r0` displacement, so the
 *   original returns 0x5C there; the value is reproduced as is. */
extern u32 FUN_060bfaa4(u32 dst, u32 src, u32 count);

u32 FUN_060b80c8(u8 **objp, u32 a, u32 b)
{
    u8 *obj = (u8 *)*objp;
    u32 total = a + b;
    u32 limit = *(u32 *)(obj + 144);

    if (total <= limit)
        return FUN_060bfaa4(limit, *(u32 *)(obj + 140),
                            (total - limit + 3) >> 2);

    return 92;   /* untouched r0: the 92 (0x5C) displacement of that load */
}
