/* ROM 0x0600545E */
// @func 0x0600545E DECOMPILED
#include "sh2.h"

extern u8 *FUN_06005416(u8 *link);

/* Intrusive list table in High Work RAM.  The index arithmetic is
 * `shll2; add r4; shll2` (x20) followed by `exts.b`, so the index is a
 * signed byte and wraps for arguments above 12.  Offset +4 of each 20-byte
 * record holds the head of a circular list. */
#define TAB_060A1368 ((u8 *)0x060A1368)

/* Walks the circular list behind TAB_060A1368[arg].+4.  A link starts with a
 * handler word at +0 and the `next` pointer at +4; the walk begins at
 * head->next (r14 = *(head+4) in the `bra` delay slot) and ends when the
 * next pointer is the head again.  A null handler means the node is not a
 * callback: FUN_06005416() unlinks it, adjusts the counters and returns the
 * successor in r0, which becomes the new r14 in the `bra` delay slot, so the
 * successor is visited on the next pass.  A non-null handler is called with
 * the link itself in r4 (`jsr @r13` + `mov r14,r4`), then the walk advances
 * from the same link. */
void FUN_0600545e(u32 idx)
{
    u8 *list = TAB_060A1368 + (s8)(idx * 20);
    u8 *p = *(u8 **)(list + 4);

    p = *(u8 **)(p + 4);
    while (p != *(u8 **)(list + 4)) {
        u32 fn = *(u32 *)p;

        if (fn == 0) {
            p = FUN_06005416(p);
        } else {
            ((void (*)(u8 *))fn)(p);
            p = *(u8 **)(p + 4);
        }
    }
}
