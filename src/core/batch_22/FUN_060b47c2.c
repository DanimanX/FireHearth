/* ROM 0x060B47C2 */
// @func 0x060B47C2 DECOMPILED
#include "sh2.h"

/* Attaches or detaches the 12-byte descriptor at 0x060C46C8 + 0x98 (pool
 * 0x060B4808 = 0x060C46C8, `mov.w 0x60b4806` = 0x0098).
 *
 * arg != 0: the descriptor is filled from the argument with the r0/r1/r2 copy
 *   helper (pool 0x060B4810 = 0x06055C34 called as (12, desc, arg)), then
 *   FUN_060b540c() provides the value stored at desc+12.
 * arg == 0: if desc+8 is non-zero the routine reports -7, otherwise desc+8,
 *   desc+12 and desc+4 are cleared.
 * Both paths return FUN_060b553a(0) (or (-7) in the busy case) as a tail call:
 * `mov #-7,r4` / `lds.l @r15+,pr` / `bra 0x60B553A` with `mov.l @r15+,r14` in
 * the branch delay slot, and the same shape with `mov #0,r4` at 0x60B47FC.
 * The store order in the idle path is desc+8, desc+12 (`bra` delay slot is
 * desc+4). */
extern u32 FUN_060b553a(u32 value);
extern u32 FUN_060b540c(void);
extern void FUN_06055c34(u32 count, void *dst, const void *src);

#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

u32 FUN_060b47c2(u32 arg)
{
    u8 *p = (u8 *)(G_060C46C8 + 0x98);

    if (arg == 0) {
        if (sh2_rd32((u32)p + 8) != 0)
            return FUN_060b553a(0xFFFFFFF9u); /* -7 */
        *(u32 *)(p + 8) = 0;
        *(u32 *)(p + 12) = 0;
        *(u32 *)(p + 4) = 0;
    } else {
        FUN_06055c34(12, p, (const void *)arg);
        *(u32 *)(p + 12) = FUN_060b540c();
    }

    return FUN_060b553a(0);
}
