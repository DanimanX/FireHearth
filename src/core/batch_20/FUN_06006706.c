/* ROM 0x06006706 */
// @func 0x06006706 DECOMPILED
#include "sh2.h"

/* Returns a bin index for the chunk pointer (a 2-byte-aligned routine, so
 * the address is not necessarily a multiple of four). */
extern u32 FUN_06006786(u32 chunk);

#define G_06083F7C ((u32 *)0x06083F7C)

/* Inserts the chunk `chunk` into the size bin that FUN_06006786(class)
 * selects, coalescing with its neighbours when they are physically
 * adjacent.
 *
 * Node layout (all words): +0 = forward link, +4 = size (in 8-byte units:
 * the listing scales it with `shll2` + `shll`, i.e. * 8, before adding it to
 * the node address to find the *next* node). The header used here is the
 * chunk minus eight bytes (`add #-8,r5`).
 *
 * Control flow, from the listing:
 *   cur = G_06083F7C[r6];                     (delay slot of the first bra)
 *   goto test;
 * scan:                                     /- 0x06006720
 *   a = cur->link;
 *   if (cur < a) goto advance;              (bf after cmp/hs)
 *   if (node > cur) goto found;
 *   if (node < a)  goto found;
 * advance:
 *   cur = cur->link;
 * test:                                     /- 0x06006730
 *   if (node <= cur) goto scan;
 *   if (node >= cur->link) goto scan;
 * found:                                    /- 0x0600673A
 *   if (node + node->size*8 == cur->link) { node->size += next->size;
 *                                           node->link = next->link; }
 *   else                                    node->link = cur->link;
 *   if (cur + cur->size*8 == node)        { cur->size += node->size;
 *                                           cur->link = node->link; }
 *   else                                    cur->link = node;
 *   G_06083F7C[idx] = cur;
 *
 * The last `mov.l 0x60067b0,r0` loads the bin base again for the store, so
 * r0 (the return value) holds 0x06083F7C when the routine returns; that is
 * faithfully what is returned here. */
u32 *FUN_06006706(u32 *chunk)
{
    u32 *node;                  /* r5 */
    u32 *cur;                   /* r4 */
    u32 idx;                    /* r6, scaled into r7 */
    u32 a, b, c;

    node = (u32 *)((u8 *)chunk - 8);
    idx = FUN_06006786((u32)chunk);
    cur = (u32 *)G_06083F7C[idx];
    goto test;

scan:
    a = *cur;
    if ((u32)cur >= a) {
        if ((u32)node > (u32)cur)
            goto found;
        if ((u32)node < a)
            goto found;
    }
    cur = (u32 *)*cur;

test:
    if ((u32)node <= (u32)cur)
        goto scan;
    a = *cur;
    if ((u32)node >= a)
        goto scan;

found:
    a = node[1];
    b = *cur;
    a = (a << 2) << 1;
    a = a + (u32)node;
    if (a == b) {
        c = cur[1];
        c = c + node[1];
        node[1] = c;
        node[0] = *(u32 *)cur[0];
    } else {
        node[0] = *cur;
    }

    b = cur[1];
    b = (b << 2) << 1;
    b = b + (u32)cur;
    if (b == (u32)node) {
        c = cur[1];
        c = c + node[1];
        cur[1] = c;
        cur[0] = node[0];
    } else {
        cur[0] = (u32)node;
    }

    G_06083F7C[idx] = (u32)cur;
    return G_06083F7C;
}
