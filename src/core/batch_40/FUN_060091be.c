/* ROM 0x060091BE */
// @func 0x060091BE DECOMPILED
#include "sh2.h"

extern void FUN_06007a80(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_060088c4(s16 id);
extern s8 FUN_06009412(s16 arg0, s16 arg1);
extern u32 FUN_060091a2(s16 id);
extern void FUN_060092ae(u32 entry);
extern void FUN_060097e2(void);

#define G_060908F8 (*(volatile u16 *)0x060908F8)
#define G_060908C0 (*(volatile u32 *)0x060908C0)
#define G_06057B60 ((volatile u32 *)0x06057B60)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060A1478 (*(volatile s16 *)0x060A1478)
#define G_060A142E (*(volatile u16 *)0x060A142E)
#define G_060A481C (*(volatile u32 *)0x060A481C)
#define G_060A1430 (*(volatile s8 *)0x060A1430)

/* Resets sprite/resource state, transitions linked-list nodes at 0x060908C0
 * from state 4 to 1, processes the stage table selected by 0x060BFBCC, and
 * finishes with a tail call to FUN_060097e2. */
void FUN_060091be(void)
{
    u32 node;
    u32 entry;
    s16 filter;
    s8 res;
    u8 flags;
    s32 bit5;
    u32 found;

    G_060908F8 = 0;
    FUN_06007a80(43, 44, 0);

    node = G_060908C0;
    while (node != 0UL) {
        if (*(volatile s8 *)(node + 19) == 4) {
            *(volatile u8 *)(node + 19) = 1;
        }
        node = *(volatile u32 *)(node + 32);
    }

    entry = G_06057B60[G_060BFBCC];
    if (entry == 0UL) {
        return;
    }

    filter = G_060A1478;
    G_060A142E = 42;

    while (*(volatile s16 *)entry >= 0) {
        FUN_060088c4(*(volatile s16 *)entry);
        res = FUN_06009412(*(volatile s16 *)(entry + 2), *(volatile s16 *)(entry + 4));
        if (res == (s8)filter) {
            flags = *(volatile u8 *)(entry + 6);
            if ((flags >> 6) != 2U) {
                if (G_060A1430 != 0) {
                    bit5 = ((flags & 0x20U) != 0U) ? 1 : 0;
                    if (bit5 != (s32)(*(volatile s8 *)(G_060A481C + 96))) {
                        entry += 12UL;
                        continue;
                    }
                }
                found = FUN_060091a2(*(volatile s16 *)entry);
                if (found != 0UL) {
                    FUN_060092ae(found);
                }
            }
        }
        entry += 12UL;
    }

    FUN_060097e2();
}
