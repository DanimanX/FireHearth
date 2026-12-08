/* ROM 0x0602CFE6 */
// @func 0x0602cfe6 DECOMPILED
#include "sh2.h"

/* One-shot table setup, guarded by the word at 0x060A4918:
 *
 *   if (G_060A4918 != 0) return;
 *   FUN_06006a50();                       -- close/stop the previous owner
 *   base  = FUN_0602ca08(0x060A7E3C);     -- r4 loaded just before the bsr
 *   G_060A4918 = base;
 *   count = *(u32 *)base;                 -- `mov.l @r13,r13`
 *   table = FUN_06006648(count * 4);      -- `shll2 r12`, result in r0
 *   G_060A491C = table;                   -- stored in the bf/s delay slot
 *   if (table == 0) for (;;) ;            -- `bra 0x0602D01A` over itself
 *
 * Then it fills the pointer table: r4 starts at base + 4 + count*4, r6 at
 * base + 4 (sizes), r7 at table, r5 = count, and the loop at 0x0602D02E does
 *    r5--; *r7++ = r4; r4 += *r6++;
 * while `tst r5,r5` stays non-zero - `count` entries.  Nothing is returned. */
#define G_060A4918 (*(volatile u32 *)0x060A4918)
#define G_060A491C (*(volatile u32 *)0x060A491C)

extern void FUN_06006a50(void);
extern u32 FUN_0602ca08(u32 p);
extern u32 FUN_06006648(u32 size);

void FUN_0602cfe6(void)
{
    u32 base;
    u32 count;
    u32 p;
    u32 *table;
    u32 *sizes;

    if (G_060A4918 != 0)
        return;

    FUN_06006a50();
    base = FUN_0602ca08(0x060A7E3C);
    G_060A4918 = base;

    count = *(volatile u32 *)base;
    table = (u32 *)FUN_06006648(count * 4);
    G_060A491C = (u32)table;
    if (table == 0)
        for (;;)
            ;   /* the retail code spins here when the allocation fails */

    p = base + 4 + count * 4;
    sizes = (u32 *)(base + 4);
    while (count != 0) {
        count--;
        *table++ = p;
        p += *sizes++;
    }
}
