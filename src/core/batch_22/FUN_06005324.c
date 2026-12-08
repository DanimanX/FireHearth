/* ROM 0x06005324 */
// @func 0x06005324 DECOMPILED
#include "sh2.h"

/* Allocate one 20-byte node from the free list of the pool described by
 * byte 15 of `obj`, link it into the ring through `obj`, and return it.
 *
 * Evidence from the listing:
 *   mov.b @(15,r13),r0 / bsr FUN_060054a0 (delay: mov r0,r4)
 *        - the index comes from byte 15 of arg1 and is handed to the pool
 *          bookkeeper.
 *   pool 0x060054D8 = 0x060A1368 (HIGH_WORK_RAM), then
 *   shll2/add/shll2 (= *20) and `exts.b` truncate the byte offset to a signed
 *   char, so the slot is  HIGH_WORK_RAM + (s8)(u8)(index * 20).
 *   mov.b @(16,r4) / tst / bt -> empty free list returns slot->w04.
 *   mov.l @(8,r4),r14           - node = slot->w08
 *   mov.l @(4,r14),r3 / mov.l r3,@(8,r4)
 *                               - slot->w08 = node->w04 (unlink from free list)
 *   byte 17 is incremented, byte 16 decremented (in-use / free counters).
 *   pool 0x060054DC = 0x06055FBC, called with (r4=node, r5=0, r6=20)
 *                               - zero the 20-byte node.
 *   node->w08 = obj, node->w04 = saved obj->w04, node->w00 = incoming r5,
 *   node->b15 = index, obj->w04 = node, and (bra delay slot) prev->w08 = node.
 *   r14 is returned through r0.
 */
extern void FUN_060054a0(u32 index);
extern void *FUN_06055fbc(void *dst, u32 value, u32 count);

#define HIGH_WORK_RAM 0x060A1368u

/* 20-byte node.  Bytes 0x0C..0x0E are never referenced by this routine, so
 * they are kept as filler; byte 0x0F is the pool index. */
typedef struct Node_06005324 Node;
struct Node_06005324 {
    u32 w00;       /* 0x00 */
    u32 w04;       /* 0x04 : ring link / free-list next */
    u32 w08;       /* 0x08 : free-list head / ring back link */
    u8  pad12[3];  /* 0x0C */
    u8  b15;       /* 0x0F : pool index */
    u8  b16;       /* 0x10 : free count */
    u8  b17;       /* 0x11 : used count */
};

Node *FUN_06005324(Node *obj, u32 value)
{
    Node *slot;
    Node *node;
    Node *prev;
    u8 index = obj->b15;

    FUN_060054a0(index);

    slot = (Node *)(HIGH_WORK_RAM + (s32)(s8)(u8)((u32)index * 20u));

    if (slot->b16 == 0)
        return (Node *)slot->w04;

    node = (Node *)slot->w08;
    prev = (Node *)obj->w04;
    slot->w08 = node->w04;
    slot->b17 = (u8)(slot->b17 + 1);
    slot->b16 = (u8)(slot->b16 - 1);

    FUN_06055fbc(node, 0, 20);

    node->w08 = (u32)obj;
    node->w04 = (u32)prev;
    node->w00 = value;
    node->b15 = index;
    obj->w04 = (u32)node;
    prev->w08 = (u32)node;
    return node;
}
