/* ROM 0x06018FF0 */
// @func 0x06018FF0 DECOMPILED
#include "sh2.h"

typedef struct Node_06018ff0 {
    u32 unk00;
    struct Node_06018ff0 *next;
    u32 unk08;
    u8  unk0c;
    s8  unk0d;
    u8  unk0e;
    s8  bucket;
} Node_06018ff0;

#define TABLE_0605DBAE ((s16 *)0x0605DBAE)
#define G_0609AB09     (*(u8 *)0x0609AB09)
#define G_0609AB0A     (*(u8 *)0x0609AB0A)

extern Node_06018ff0 *FUN_06007eb6(s16 id, u16 sub, s32 bucket);
extern Node_06018ff0 *FUN_06007e92(s16 id, u16 sub, Node_06018ff0 *head);
extern void FUN_06007ffc(Node_06018ff0 *p);
extern void FUN_0602c8ca(s32 handle);

void FUN_06018ff0(void)
{
    s32 i;
    Node_06018ff0 *p;

    for (i = 0; i < 9; i++) {
        p = FUN_06007eb6(TABLE_0605DBAE[i], 0, 0);
        if (p != 0) {
            if (TABLE_0605DBAE[i] == 210) {
                s32 unk = p->unk0d;
                if (unk != -1 && unk != 0) {
                    FUN_0602c8ca(unk);
                }
            }
            do {
                FUN_06007ffc(p);
                if (p->next == 0) {
                    break;
                }
                p = FUN_06007e92(TABLE_0605DBAE[i], 0, p->next);
            } while (p != 0);
        }

        p = FUN_06007eb6(TABLE_0605DBAE[i], 0, 4);
        if (p != 0) {
            do {
                FUN_06007ffc(p);
                if (p->next == 0) {
                    break;
                }
                p = FUN_06007e92(TABLE_0605DBAE[i], 0, p->next);
            } while (p != 0);
        }
    }

    G_0609AB09 = 0;
    G_0609AB0A = 0;
}
