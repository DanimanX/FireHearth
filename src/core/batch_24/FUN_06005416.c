/* ROM 0x06005416 */
// @func 0x06005416 DECOMPILED
#include "sh2.h"

/* One entry of the bucket table at 0x060A1368; stride 20, head list at +8,
 * two byte counters at +16 and +17. */
typedef struct Bucket {
    u32 f00;    /* +0  */
    u32 f04;    /* +4  */
    u32 head;   /* +8  */
    u32 f0C;    /* +12 */
    u8  cnt10;  /* +16 */
    u8  cnt11;  /* +17 */
} Bucket;

/* List node: next at +4, prev at +8, bucket selector byte at +15, scratch
 * bytes at +12/+13/+14/+16/+17 cleared while unlinking. */
typedef struct Node {
    u32 f00;    /* +0  */
    u32 next;   /* +4  */
    u32 prev;   /* +8  */
    u8  f0C;    /* +12 */
    u8  f0D;    /* +13 */
    u8  f0E;    /* +14 */
    u8  idx;    /* +15 index into the 0x060A1368 bucket table */
    u8  f10;    /* +16 */
    u8  f11;    /* +17 */
} Node;

/* Unlinks *n from the doubly-linked list it is on and pushes it onto the head
 * of its own bucket list:
 *   n->next->prev = n->prev;  n->prev->next = n->next;
 *   b = 0x060A1368 + (s8)(n->idx * 20);
 *   n->f00 = 0, n->f0E/f0D/f0C/f11/f10 = 0;
 *   n->next = b->head;  b->head = n;
 *   b->cnt11--;  b->cnt10++;
 * The pool literal at 0x060054D8 is 0x060A1368.  `exts.b` on the bucket
 * offset is why the index is truncated to a signed byte.  The `rts` delay slot
 * (`mov r6,r0`) returns the link that came after n, so the result is an
 * unsigned word. */
u32 FUN_06005416(Node *n)
{
    Bucket *b;
    u32 next = n->next;
    s32 off;

    ((Node *)n->next)->prev = n->prev;
    ((Node *)n->prev)->next = n->next;

    off = (s8)(n->idx * 20);
    b = (Bucket *)(0x060A1368 + off);

    n->f00 = 0;
    n->f0E = 0;
    n->f0D = 0;
    n->f0C = 0;
    n->f11 = 0;
    n->f10 = 0;

    n->next = b->head;
    b->head = (u32)n;

    b->cnt11 = (u8)(b->cnt11 - 1);
    b->cnt10 = (u8)(b->cnt10 + 1);

    return next;
}
