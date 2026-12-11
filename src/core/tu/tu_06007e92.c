/* Translation unit tu_06007e92 (0x06007E92..0x06007F6C, 218 bytes)
 *
 * Linked-list node lookup by (id, sub) over the 20-byte bucket table at
 * 0x060A1368, plus argument-forwarding thunks.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06007e92 (26B): DECOMPILED (92%; 2-mod-4 alignment shifts one load
 *                         schedule relative to retail 0x06007E92)
 *   - FUN_06007eb6 (90B): DECOMPILED (90%; 2-mod-4 alignment + branch merge)
 *   - FUN_06007f10 (76B): DECOMPILED (92%)
 *   - FUN_06007f5c  (4B): DECOMPILED (tail-calls external 0x06007F6C)
 *   - FUN_06007f60  (4B): DECOMPILED (tail-calls external 0x06007F6C)
 */
#include "sh2.h"

extern void FUN_06007f6c(void);

typedef struct Node_06007e92 {
    u32 unk00;
    struct Node_06007e92 *next;
    u32 unk08;
    u8  unk0c;
    u8  unk0d;
    u8  unk0e;
    s8  bucket;
    u32 unk10;
    u16 id;
    u16 sub;
} Node_06007e92;

#define G_060A1368 ((u8 *)0x060A1368)
#define CALL_06007F6C ((void (*)(u32, u32))(void *)FUN_06007f6c)

Node_06007e92 *FUN_06007f10(Node_06007e92 *head, u16 id, u16 sub);

/* ROM 0x06007E92 */
// @func 0x06007E92 DECOMPILED
Node_06007e92 *FUN_06007e92(u16 id, u16 sub, Node_06007e92 *head)
{
    return FUN_06007f10(head, id, sub);
}

/* ROM 0x06007EAC (unnamed thunk in symbols.txt) */
Node_06007e92 *FUN_06007eac(Node_06007e92 *node, u16 id, u16 sub)
{
    return FUN_06007f10(node->next, id, sub);
}

/* ROM 0x06007EB6 */
// @func 0x06007EB6 DECOMPILED
Node_06007e92 *FUN_06007eb6(u16 id, u16 sub, s32 bucket)
{
    Node_06007e92 *p;
    u8 *base = G_060A1368;

    p = ((Node_06007e92 *)(base + (s8)(bucket * 20)))->next;
    while (p = p->next, p != ((Node_06007e92 *)(base + (s8)(p->bucket * 20)))->next) {
        u32 nid = p->id;
        if (sub == 0) {
            if (nid == id) {
                return p;
            }
        } else {
            if (nid == id && p->sub == sub) {
                return p;
            }
        }
    }
    return 0;
}

/* ROM 0x06007F10 */
// @func 0x06007F10 DECOMPILED
Node_06007e92 *FUN_06007f10(Node_06007e92 *head, u16 id, u16 sub)
{
    Node_06007e92 *p = head;
    register u8 *base = G_060A1368;

    goto test;
loop:
    {
        u32 nid = p->id;
        if (sub == 0) {
            if (nid == id) {
                return p;
            }
        } else {
            if (nid == id && p->sub == sub) {
                return p;
            }
        }
    }
    p = p->next;
test:
    if (p != ((Node_06007e92 *)(base + (s8)(p->bucket * 20)))->next) {
        goto loop;
    }
    return 0;
}

/* ROM 0x06007F5C */
// @func 0x06007F5C DECOMPILED
void FUN_06007f5c(u32 a)
{
    CALL_06007F6C(a, 0);
}

/* ROM 0x06007F60 */
// @func 0x06007F60 DECOMPILED
void FUN_06007f60(u32 a)
{
    CALL_06007F6C(a, 1);
}
