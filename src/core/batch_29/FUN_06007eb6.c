/* ROM 0x06007EB6 */
// @func 0x06007EB6 DECOMPILED
#include "sh2.h"

/* Searches the bucket table at 0x060A1368 for the node whose +20 halfword is
 * arg1 (and whose +22 halfword is arg2 when arg2 is non-zero).  Returns the
 * node address, or 0 when the chain has been walked once.
 *
 * Evidence:
 *   pool 0x06007F68 = 0x060A1368 (HIGH_WORK_RAM) is the bucket base.
 *   The start node is `base + (signed char)(bucket * 0x14)`: the listing
 *   builds 20*bucket with shll2/add/shll2 and then truncates it through
 *   `exts.b r7,r7`, so only the low byte of the bucket index survives and it
 *   is sign-extended; the next pointer is `mov.l @(4,r7),r7`.
 *   Each node is 0x14 (20) bytes wide in the bucket table and carries its
 *   next pointer at +4, a u8 bucket index at +15, and two halfwords at +20
 *   (`mov.w @(20,r7)`) and +22 (`mov.w @(22,r7)`).
 *   arg2 == 0 selects the "id only" path (`tst r2,r2` / `bf/s`).
 *   The walk ends (`r0 = 0`) when the freshly loaded next node is the head of
 *   its own bucket: `base + (signed char)(node[15] * 20) + 4 == node`.
 *   Only r4/r5/r6 are read, so the signature is three 32-bit arguments; the
 *   comparisons use the zero-extended halfwords (`extu.w`). */
u32 FUN_06007eb6(u32 id, u32 sub, u32 bucket)
{
    u8 *base = (u8 *)0x060A1368;
    u8 *p = *(u8 **)(base + (s8)(u8)(bucket * 20) + 4);
    u32 want_id = id & 0xFFFF;
    u32 want_sub = sub & 0xFFFF;

    for (;;) {
        u32 node_id = *(u16 *)(p + 20) & 0xFFFF;

        if (want_sub == 0) {
            if (node_id == want_id)
                return (u32)p;
        } else if (node_id == want_id &&
                   (*(u16 *)(p + 22) & 0xFFFF) == want_sub) {
            return (u32)p;
        }
        p = *(u8 **)(p + 4);
        if (*(u32 *)(base + (s8)(u8)(p[15] * 20) + 4) == (u32)p)
            return 0;
    }
}
