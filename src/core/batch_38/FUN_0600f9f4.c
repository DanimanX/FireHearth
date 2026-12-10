/* ROM 0x0600F9F4 */
// @func 0x0600F9F4 DECOMPILED
#include "sh2.h"

extern void FUN_06007bac(void);

/* Walks the circular list anchored at 0x060A1368[list_id] (20-byte entries)
 * and updates byte +0x86 on matching nodes when mode is 2 or 3, invoking
 * FUN_06007bac() after each update and once at the end. */
void FUN_0600f9f4(s32 list_id, s16 mode)
{
    s8 off;
    u32 node;
    u32 next;
    u16 flags;
    u16 flags2;
    s8 node_list;
    s8 head_off;
    u32 head;

    off = (s8)((list_id * 5) * 4);
    node = *(u32 *)(0x060A1368 + (s32)off + 4);
    node = *(u32 *)(node + 4);

    for (;;) {
        node_list = *(s8 *)(node + 15);
        head_off = (s8)(((s32)node_list * 5) * 4);
        head = *(u32 *)(0x060A1368 + (s32)head_off + 4);
        if (node == head) {
            break;
        }

        flags = *(u16 *)(node + 0x82);
        next = *(u32 *)(node + 4);

        if ((flags & 1) == 0) {
            flags2 = *(u16 *)(node + 0x80);
            if ((flags2 & 0x20) == 0) {
                node = next;
                continue;
            }
        }

        if ((flags & 2) == 0) {
            node = next;
            continue;
        }

        if (mode == 2) {
            *(s8 *)(node + 0x86) = -85;
            FUN_06007bac();
        } else if (mode == 3) {
            *(s8 *)(node + 0x86) = *(s8 *)(node + 0x87);
            FUN_06007bac();
        }

        node = *(u32 *)(node + 4);
    }

    FUN_06007bac();
}
