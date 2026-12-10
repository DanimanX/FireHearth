/* Translation unit tu_060b0c30 (0x060B0C30..0x060B0DB8, 392 bytes)
 *
 * Best-fit VRAM free-list allocator and coalescing free routine.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - vdp1_vram_alloc (118B): DECOMPILED (86%; SHC 5.0r32 peels initial while
 *                                      check into bt.s instead of bra)
 *   - FUN_060b0ca6 (226B): DECOMPILED (88%; 94% mnem, minor scheduling/regalloc
 *                                      diff on prologue)
 */
#include "sh2.h"

typedef struct VramBlock {
    struct VramBlock *next;
    u16 size;
} VramBlock;

#define G_060C3C10 (*(u32 *)0x060C3C10)
#define G_060C3C58 (*(VramBlock **)0x060C3C58)

/* ROM 0x060B0C30 */
// @func 0x060B0C30 DECOMPILED
u32 vdp1_vram_alloc(u16 size)
{
    VramBlock *cur;
    VramBlock *prev;
    VramBlock *best;
    VramBlock *best_prev;
    u16 best_size;
    u16 cur_size;
    u32 ret;

    best = 0;
    best_prev = 0;
    ret = 0;
    best_size = 0xFFFF;
    cur = G_060C3C58;
    prev = 0;

    while (cur != 0) {
        cur_size = cur->size;
        if (size <= cur_size && best_size > cur_size) {
            best_size = cur_size;
            best = cur;
            best_prev = prev;
        }
        prev = cur;
        cur = cur->next;
    }

    if (best != 0) {
        u16 rem;
        best->size -= size;
        rem = best->size;
        ret = (((u32)rem << 5) + (u32)best - G_060C3C10) >> 3;
        if (rem == 0 && best_prev != 0) {
            best_prev->next = best->next;
        }
    }

    return ret;
}

/* ROM 0x060B0CA6 */
// @func 0x060B0CA6 DECOMPILED
void FUN_060b0ca6(u16 addr_units, u16 size_units)
{
    u32 base;
    VramBlock *block;
    u32 block_end;
    VramBlock *heap_end;
    VramBlock **head_ptr;
    VramBlock *prev;
    VramBlock *cur;
    VramBlock *next;
    u32 prev_end;

    base = G_060C3C10;
    block = (VramBlock *)(base + ((u32)addr_units << 3));
    block_end = (u32)block + ((u32)size_units << 5);
    heap_end = (VramBlock *)(base + 0x00080000);
    head_ptr = (VramBlock **)0x060C3C58;
    cur = *head_ptr;
    prev = (VramBlock *)base;

    for (;;) {
        next = cur->next;
        if (prev <= block && block < cur) {
            if (prev == (VramBlock *)base) {
                if (block_end == (u32)cur) {
                    block->next = next;
                    block->size = (u16)(cur->size + size_units);
                } else {
                    block->next = *head_ptr;
                    block->size = size_units;
                }
                *head_ptr = block;
                return;
            }

            if (cur == heap_end) {
                prev_end = (u32)prev + ((u32)prev->size << 5);
                if (prev_end == (u32)block) {
                    prev->size = (u16)(prev->size + size_units);
                } else {
                    prev->next = block;
                    block->next = 0;
                    block->size = size_units;
                }
                return;
            }

            prev_end = (u32)prev + ((u32)prev->size << 5);
            if (prev_end == (u32)block && block_end < (u32)cur) {
                prev->size = (u16)(prev->size + size_units);
            } else if (prev_end < (u32)block && block_end == (u32)cur) {
                block->next = next;
                block->size = (u16)(cur->size + size_units);
                prev->next = block;
            } else if (prev_end < (u32)block && block_end < (u32)cur) {
                block->next = cur;
                block->size = size_units;
                prev->next = block;
            } else {
                prev->next = next;
                prev->size = (u16)(prev->size + size_units);
                prev->size = (u16)(prev->size + cur->size);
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
