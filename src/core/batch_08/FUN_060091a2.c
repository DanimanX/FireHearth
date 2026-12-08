/* ROM 0x060091A2 */
// @func 0x060091A2 DECOMPILED
#include "sh2.h"

#define G_060908C0 (*(volatile u32 *)0x060908C0) /* list head */

/* Singly linked list search: each node starts with a u16 id and keeps the
 * next pointer at +0x20. Returns the matching node, or 0 when the list ends.
 * The pool load of the head sits in the `bra` delay slot, so the head is read
 * before the first test. */
u32 FUN_060091a2(u32 id)
{
    u32 node = G_060908C0;

    while (node != 0) {
        if (*(volatile u16 *)node == id)
            return node;
        node = *(volatile u32 *)(node + 0x20);
    }

    return 0;
}
