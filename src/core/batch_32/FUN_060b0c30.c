/* ROM 0x060B0C30 */
// @func 0x060B0C30 DECOMPILED
#include "sh2.h"

#define G_060C3C58 (*(u32 *)0x060C3C58)
#define G_060C3C10 (*(u32 *)0x060C3C10)

/* Walks a linked list starting at HIGH_WORK_RAM[0x060C3C58], finds the node
   with the smallest key at offset 4 (bounded by 0xFFFF), decrements that key,
   and optionally stores the node's first word into a caller-supplied output
   pointer. Returns a computed value derived from the key and a base address. */
u32 FUN_060b0c30(u32 *output_ptr)
{
    u32 *list_head;
    u32 *current_node;
    u32 *best_node;
    u32 *prev_node;
    u32 best_key;
    u32 current_key;
    u32 result;
    u32 temp;

    list_head = (u32 *)G_060C3C58;
    current_node = 0;
    best_node = 0;
    prev_node = 0;
    best_key = 0;
    current_key = 0;

    /* Loop: traverse linked list to find node with smallest key at offset 4 */
    do {
        current_node = list_head;
        current_key = *(u16 *)(current_node + 4);

        /* If no best found yet, or current key < best key, or best key > 0xFFFF */
        if (best_node == 0 || current_key < best_key || best_key > 0xFFFF) {
            best_node = current_node;
            best_key = current_key;
            prev_node = current_node;
        }

        list_head = *(u32 **)current_node;
    } while (list_head != 0);

    result = 0;

    if (best_node != 0) {
        /* Decrement the key at offset 4 of the best node */
        temp = *(u16 *)(best_node + 4);
        temp = temp - best_key;
        *(u16 *)(best_node + 4) = (u16)temp;

        /* Compute result: (temp * 32 + best_node - base_address) >> 3 */
        result = (temp * 32 + (u32)best_node - (u32)G_060C3C10) >> 3;

        /* If output_ptr is non-null and prev_node is non-null, store first word */
        if (output_ptr != 0 && prev_node != 0) {
            *output_ptr = *best_node;
        }
    }

    return result;
}
