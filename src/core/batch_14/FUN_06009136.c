/* ROM 0x06009136 */
// @func 0x06009136 DECOMPILED
#include "sh2.h"

extern void thunk_thunk_FUN_06006706(u32);

/* 0x060908C0 holds the head of a singly linked list of callbacks.  Each node
 * carries the callback pointer at +0x14 and the next link at +0x20; the walk
 * reloads the link only after the callback returned (mov.l @(32,r14),r14 is
 * the last instruction of the loop body).  The list head is cleared at the
 * end. */
#define G_060908C0 (*(volatile u8 **)0x060908C0)

void FUN_06009136(void)
{
    volatile u8 *node = G_060908C0;

    while (node != 0) {
        u32 cb = *(volatile u32 *)(node + 0x14);

        if (cb != 0)
            thunk_thunk_FUN_06006706(cb);
        node = *(volatile u8 **)(node + 0x20);
    }
    G_060908C0 = 0;
}
