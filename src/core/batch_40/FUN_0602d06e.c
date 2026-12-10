/* ROM 0x0602D06E */
// @func 0x0602D06E DECOMPILED
#include "sh2.h"

extern u8 FUN_060b34be(u8 *cmd);

#define G_060A4918 (*(volatile u32 *)0x060A4918)
#define G_060A491C (*(volatile u32 *)0x060A491C)

/* Allocates a free slot in the 7-entry uncached table at 0x2609D164 (stride 12)
 * for sound/stream index arg0, populates its metadata from 0x060A491C and
 * 0x060A4918, and submits a 10-byte command via FUN_060b34be (up to 100 tries). */
void FUN_0602d06e(u16 arg0, u8 arg1, u8 arg2)
{
    u8 cmd[12];
    u32 idx;
    u32 base_table;
    u32 entry;
    s32 rem;
    s32 tries;

    idx = (u32)arg0;
    base_table = G_060A4918;
    if (*(volatile u32 *)base_table <= idx) {
        return;
    }

    entry = 0x2609D164UL;
    for (rem = 7; rem != 0; rem--, entry += 12UL) {
        if (*(volatile u32 *)(entry + 4) == 0UL) {
            *(volatile u32 *)entry = *(volatile u32 *)(G_060A491C + (idx << 2));
            *(volatile u8 *)(entry + 8) = arg1;
            *(volatile u8 *)(entry + 9) = arg1;
            *(volatile u32 *)(entry + 4) = *(volatile u32 *)(G_060A4918 + (idx << 2) + 4);
            *(volatile u8 *)(entry + 10) = 0;

            cmd[0] = 6;
            cmd[1] = 7;
            cmd[2] = arg2;
            *(u16 *)(cmd + 4) = 0x7800U;
            cmd[6] = 2;
            cmd[7] = 0;
            cmd[8] = 2;
            cmd[9] = 0;

            for (tries = 0; tries < 100; tries++) {
                if (FUN_060b34be(cmd) == 0) {
                    break;
                }
            }
            return;
        }
    }
}
