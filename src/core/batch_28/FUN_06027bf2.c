/* ROM 0x06027BF2 */
// @func 0x06027BF2 DECOMPILED
#include "sh2.h"

/* Initialises four 76-byte records at 0x060A14E0.
 *
 * The first halfword table is addressed as 0x060A174E + 8*(s16)index + 2*i
 * (exts.w on the argument, then shll2/shll, and r14 = 2*i inside the loop);
 * the second table at 0x0606865E is indexed by i directly.  Per element:
 * record[10] = table1 element, then FUN_060ab330(table2 element, record) with
 * the record pointer in r5.  The original unrolls the body twice (r12 += 2
 * against r8 = 4) and `exts.w r12` makes the exit test a signed compare, so
 * the loop is written as four signed-counted iterations. */
extern void FUN_060ab330(s16 value, void *record);

#define G_060A174E ((const volatile u16 *)0x060A174E)
#define G_0606865E ((const volatile u16 *)0x0606865E)

void FUN_06027bf2(s16 index)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 *record = (u8 *)(0x060A14E0 + 76 * i);

        *(volatile u16 *)(record + 10) = G_060A174E[4 * index + i];
        FUN_060ab330((s16)G_0606865E[i], record);
    }
}
