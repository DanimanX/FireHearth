/* ROM 0x06006664 */
// @func 0x06006664 DECOMPILED
#include "sh2.h"

/* First-fit block allocator over a per-bucket free list.
 *
 *   r6 = ((size + 7) >> 3) + 1   -- `add #7` / `shlr2` / `shlr` / `add #1`,
 *                                   i.e. the request rounded up to 8-byte
 *                                   units plus one header unit;
 *   r0 = 0x06083F7C + (bucket & 0xFFFF) * 4   -- `mov.l 0xFFFF` / `and` /
 *                                   `shll2` / `add`, so the bucket index is a
 *                                   halfword and the slot holds a u32;
 *   r5 = *slot, r4 = *r5         -- the slot points at a node-like head whose
 *                                   first word is the first block;
 *   *4(r4) = block size          -- compared with the request by `cmp/hs`.
 * Walk: while the block is too small, r5 takes over the current node and r4
 * follows *r4; the walk stops when the node pointer equals the value held in
 * the slot (`mov.l @r0,r2` / `cmp/eq r2,r4`), i.e. on the circular head, and
 * then returns 0.
 * Exact fit (size == need): unlink with *r5 = *r4.
 * Larger block (size > need): the tail keeps `size - need` units at
 * `node + (size - need) * 8` (`shll2`/`shll` = *8) and the requested part is
 * stamped as `need`.
 * Both success paths then write r5 back to the slot and return node + 8 (the
 * `add #8,r0` in the `rts` delay slot), i.e. the payload past the header. */
#define G_06083F7C (*(u32 *)0x06083F7C)

u32 FUN_06006664(u32 size, u16 bucket)
{
    u32 *slot;
    u32  prev;
    u32  node;
    u32  need;

    need = ((size + 7u) >> 3) + 1u;
    slot = (u32 *)(0x06083F7Cu + (u32)bucket * 4u);
    prev = *slot;
    node = *(u32 *)prev;

    for (;;) {
        u32 nsize = *(u32 *)(node + 4);

        if (nsize < need) {
            if (*slot == node)              /* mov.l @r0,r2 / cmp/eq r2,r4 */
                return 0;                   /* rts / mov #0,r0          */
            prev = node;                    /* mov r4,r5                */
            node = *(u32 *)node;            /* rts-delay style walk-on  */
            continue;
        }

        if (nsize == need) {
            *(u32 *)prev = *(u32 *)node;    /* *r5 = *r4                */
        } else {
            u32 rest = nsize - need;

            *(u32 *)(node + 4) = rest;
            node += rest << 3;
            *(u32 *)(node + 4) = need;
        }

        *slot = prev;                       /* mov.l r5,@r0             */
        return node + 8;                    /* mov r4,r0 / add #8,r0    */
    }
}
