/* ROM 0x06008662 */
// @func 0x06008662 DECOMPILED
#include "sh2.h"

extern void FUN_060086e0(u8 *p, s32 flag);

#define G_060A1453 (*(volatile u8 *)0x060A1453)

/* Walks a circular list of 20-byte records and calls FUN_060086e0 on each of
 * them, selecting the flag from bits 0 and 1 of the byte at 0x060A1453.
 *
 * The list head is derived from the argument: r14 = ((arg<<2)+arg)<<2 is
 * arg*20, then `exts.b` makes the offset a signed byte before it is added to
 * the table base 0x060A1368, i.e. the table is indexed by
 * (s8)(arg*20) -- the record size is 20 bytes (0x14).
 *
 * From the base the code follows the +4 link twice, so the iteration starts
 * two links in. Each visited record is identified by the byte at +15, which
 * indexes the same table again (`mov.b @(15,r14)`, then *20, `exts.b`,
 * +0x060A1368) to fetch the expected next link at +4; the loop continues
 * while that link is the record itself.
 *
 * The calls get `r14 + 20` as their pointer: the `add #20,r4` sits in the
 * `bsr` delay slot, so it is the argument the callee sees. Flags 1 and 0 come
 * from `mov #1` / `mov #0` in r5, tested against r11=1 and r10=2. */
void FUN_06008662(u32 index)
{
    u32 node;
    u32 k;

    if (G_060A1453 == 0)
        return;

    node = 0x060A1368u + (u32)(s32)(s8)(index * 20);
    node = *(volatile u32 *)(node + 4);
    node = *(volatile u32 *)(node + 4);

    for (;;) {
        k = *(volatile u8 *)(node + 15);
        if (*(volatile u32 *)(0x060A1368u + (u32)(s32)(s8)(k * 20) + 4)
            != node)
            break;
        if (G_060A1453 & 1)
            FUN_060086e0((u8 *)(node + 20), 1);
        if (G_060A1453 & 2)
            FUN_060086e0((u8 *)(node + 20), 0);
        node = *(volatile u32 *)(node + 4);
    }
}
