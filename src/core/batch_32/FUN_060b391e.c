/* ROM 0x060B391E */
// @func 0x060B391E DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM_060C46A4 (*(u32 *)0x060C46A4)
#define HIGH_WORK_RAM_060C46C0 (*(u32 *)0x060C46C0)

/* Walks a linked list starting from the head pointer, checking a byte flag
   at offset 0 of each node. If the flag is set, advances the cursor by 16
   bytes and continues; if clear, returns 1. If the cursor exceeds the
   boundary at head+112, returns 0. If the initial flag is already clear,
   resets the head to the base address and returns 0. */
u32 FUN_060b391e(void)
{
    u32 *base_ptr;
    u32 *cursor_ptr;
    u32 *node;
    u32 limit;
    u32 flag;

    base_ptr = &HIGH_WORK_RAM_060C46A4;
    cursor_ptr = &HIGH_WORK_RAM_060C46C0;

    node = *cursor_ptr;
    flag = *(u8 *)node;

    if (flag == 0) {
        /* Initial flag is clear: reset cursor to base and return 0 */
        *cursor_ptr = *base_ptr;
        return 0;
    }

    /* Main loop: advance through linked list nodes */
    for (;;) {
        limit = *base_ptr + 112;
        node = *cursor_ptr;

        if (node >= limit) {
            /* Cursor exceeded boundary: return 0 */
            return 0;
        }

        node = *cursor_ptr + 16;
        *cursor_ptr = node;

        for (;;) {
            limit = *base_ptr + 112;
            node = *cursor_ptr;

            if (node >= limit) {
                /* Cursor exceeded boundary: return 0 */
                return 0;
            }

            node = *cursor_ptr;
            flag = *(u8 *)node;

            if (flag == 0) {
                /* Flag clear: return 1 (found) */
                return 1;
            }

            node = *cursor_ptr + 16;
            *cursor_ptr = node;
        }
    }
}
