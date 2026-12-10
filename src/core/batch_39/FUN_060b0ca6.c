/* ROM 0x060B0CA6 */
// @func 0x060B0CA6 DECOMPILED
#include "sh2.h"

void FUN_060b0ca6(u16 addr_units, u16 size_units)
{
    u32 base;
    u32 block;
    u32 block_end;
    u32 heap_end;
    u32 *head_ptr;
    u32 prev;
    u32 cur;
    u32 next;
    u32 prev_end;

    base = *(u32 *)0x060C3C10;
    block = base + ((u32)addr_units << 3);
    block_end = block + ((u32)size_units << 5);
    heap_end = base + 0x00080000;
    head_ptr = (u32 *)0x060C3C58;
    cur = *head_ptr;
    prev = base;

    for (;;) {
        next = *(u32 *)cur;
        if (prev <= block && block < cur) {
            if (prev == base) {
                if (block_end == cur) {
                    *(u32 *)block = next;
                    *(u16 *)(block + 4) = (u16)(*(u16 *)(cur + 4) + size_units);
                } else {
                    *(u32 *)block = *head_ptr;
                    *(u16 *)(block + 4) = size_units;
                }
                *head_ptr = block;
                return;
            }

            if (cur == heap_end) {
                prev_end = prev + ((u32)(*(u16 *)(prev + 4)) << 5);
                if (prev_end == block) {
                    *(u16 *)(prev + 4) = (u16)(*(u16 *)(prev + 4) + size_units);
                } else {
                    *(u32 *)prev = block;
                    *(u32 *)block = 0;
                    *(u16 *)(block + 4) = size_units;
                }
                return;
            }

            prev_end = prev + ((u32)(*(u16 *)(prev + 4)) << 5);
            if (prev_end == block && block_end < cur) {
                *(u16 *)(prev + 4) = (u16)(*(u16 *)(prev + 4) + size_units);
            } else if (prev_end < block && block_end == cur) {
                *(u32 *)block = next;
                *(u16 *)(block + 4) = (u16)(*(u16 *)(cur + 4) + size_units);
                *(u32 *)prev = block;
            } else if (prev_end < block && block_end < cur) {
                *(u32 *)block = cur;
                *(u16 *)(block + 4) = size_units;
                *(u32 *)prev = block;
            } else {
                *(u32 *)prev = next;
                *(u16 *)(prev + 4) = (u16)(*(u16 *)(prev + 4) + size_units);
                *(u16 *)(prev + 4) = (u16)(*(u16 *)(prev + 4) + *(u16 *)(cur + 4));
            }
            return;
        }

        if (cur == heap_end) {
            return;
        }
        prev = cur;
        cur = next;
        if (cur == 0) {
            cur = heap_end;
        }
    }
}
