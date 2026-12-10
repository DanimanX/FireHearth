/* ROM 0x0600FAD8 */
// @func 0x0600FAD8 DECOMPILED
#include "sh2.h"

/* Walks the linked list starting at (*(u8 **)0x060A1380)->next and collects up
 * to 16 matching entity pointers into out_list, terminating with NULL if fewer
 * than 16 entries were collected. */
#define G_LIST_HEAD_060A137C ((u8 *)0x060A137C)
#define G_LIST_SENTINELS     ((u8 *)0x060A136C)

void FUN_0600fad8(u8 **out_list, s8 check_extra)
{
    u8 *node;
    u8 *sentinel;
    s16 count;
    u16 flags82;
    u16 flags80;
    s8  list_off;

    count = 0;
    node = *(u8 **)(G_LIST_HEAD_060A137C + 4);

    for (;;) {
        node = *(u8 **)(node + 4);
        list_off = (s8)(*(s8 *)(node + 15) * 20);
        sentinel = *(u8 **)(G_LIST_SENTINELS + list_off);
        if (node == sentinel) {
            break;
        }

        if (count == 16) {
            continue;
        }

        flags82 = *(u16 *)(node + 0x82);
        if ((flags82 & 1) == 0) {
            flags80 = *(u16 *)(node + 0x80);
            if ((flags80 & 32) == 0) {
                continue;
            }
        }

        if ((flags82 & 2) == 0) {
            continue;
        }
        if ((flags82 & 4) != 0) {
            continue;
        }
        if (*(s16 *)(node + 92) == 1024) {
            continue;
        }
        if (*(s8 *)(node + 137) <= 0) {
            continue;
        }

        if (check_extra != 0) {
            if (*(s8 *)(node + 142) == 0) {
                continue;
            }
            if (*(s8 *)(node + 147) == 0) {
                continue;
            }
        }

        out_list[count] = node;
        count++;
    }

    if (count < 16) {
        out_list[count] = (u8 *)0;
    }
}
