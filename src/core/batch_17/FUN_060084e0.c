/* ROM 0x060084E0 */
// @func 0x060084E0 DECOMPILED
#include "sh2.h"

/* Unlinks one node from the bucket lists at 0x060A1368 (20-byte entries,
 * +4 = list head, +15 = bucket number).
 *
 * The start node comes from the argument's bucket, two +4 links deep, with the
 * bucket offset sign-extended from a byte (`exts.b` after `add`/`shll2`, so
 * the address wraps within 256 bytes). The walk stops when the node's own
 * bucket head points back at it -- i.e. the node is not a chain member any
 * more.
 *
 * For each node, `v` is the zero-extended word at +0x82 and r13 (kept at 1 for
 * the whole routine) steers the two filters: a set bit 0 goes to the +4 test,
 * otherwise the word at +0x80 must have bit 5 clear or r13 must be zero to
 * skip; the +4 test then picks the callback path at +0xC8, invoked with the
 * node advanced by 20 bytes. The chain is always advanced through the +4 link
 * (preloaded into r5 in the `bt/s` delay slot). */
void FUN_060084e0(u32 a)
{
    u8 *base = (u8 *)0x060A1368;
    u8 *node;
    u8 *next;
    u32 flag;
    u32 v;
    u32 cb;
    s8 off;

    flag = 1;
    off = (s8)(20 * a);
    node = (u8 *)*(vu32 *)(base + off + 4);
    node = (u8 *)*(vu32 *)(node + 4);

    for (;;) {
        off = (s8)(20 * (u32)*(volatile u8 *)(node + 15));
        if (*(vu32 *)(base + off + 4) == (u32)node)
            break;

        v = *(vu16 *)(node + 0x82);
        next = (u8 *)*(vu32 *)(node + 4);

        if ((v & flag) != 0) {
            if (flag != 0)
                goto l26;
        }
        if ((*(vu16 *)(node + 0x80) & 32) != 0) {
            if (flag != 0)
                goto l26;
        }
        goto l2a;

    l26:
        if ((v & 4) == 0)
            goto l2e;

    l2a:
        node = next;
        continue;

    l2e:
        cb = *(vu32 *)(node + 0xC8);
        if (cb != 0)
            ((void (*)(u8 *))cb)(node + 20);
        node = (u8 *)*(vu32 *)(node + 4);
    }
}
