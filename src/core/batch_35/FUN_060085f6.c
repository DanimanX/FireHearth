/* ROM 0x060085F6 */
// @func 0x060085F6 DECOMPILED
#include "sh2.h"

/* Searches a circular intrusive linked list in the table at 0x060A1368
 * (20-byte entries; offset +4 holds the sentinel node pointer) for a node
 * whose u32 field at offset 0xBC matches target.  Returns the matching node
 * pointer, or 0 if the walk returns to the sentinel. */
#define LIST_TABLE_BASE ((u32)0x060A1368)

void *FUN_060085f6(u32 target, s32 list_idx)
{
    u8 *node;
    u8 *sentinel;

    node = *(u8 **)(LIST_TABLE_BASE + (s32)(s8)(list_idx * 20) + 4);
    for (;;) {
        node = *(u8 **)(node + 4);
        sentinel = *(u8 **)(LIST_TABLE_BASE + (s32)(s8)((*(s8 *)(node + 15)) * 20) + 4);
        if (node == sentinel) {
            return (void *)0;
        }
        if (*(u32 *)(node + 0xBC) == target) {
            return (void *)node;
        }
    }
}
