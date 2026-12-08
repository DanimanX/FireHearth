/* ROM 0x060B7F8E */
// @func 0x060B7F8E DECOMPILED
#include "sh2.h"

/* Clears one bit of the flag word at 0x060C556C, or reports 0x0201 through
 * FUN_060b7c68 when the bit was not set.
 *
 *   idx  = ((s32)addr - 0x060C4758) >> 4;      -- `sub` then two `shar`
 *   bit  = *(u32 *)(0x060C567C + idx * 4);     -- pool 0x060B7FE4
 *   if ((*(u32 *)0x060C556C & bit) == 0) {     -- bool 1: tst / bf
 *       FUN_060b7c68(0x0201);                  -- tail call, r4 = inline half
 *       return;                                  0x0201 at 0x060B7FDA
 *   }
 *   FUN_060b82fc(addr);                        -- r4 is still the argument
 *   v = *(u32 *)0x060C556C & ~bit;
 *   *(u32 *)0x060C556C = v;
 *   if (v == 0) *(u32 *)0x060C4754 = 0;
 *
 * The `bf/s` at 0x060B7FB0 jumps past the literal pool to 0x060B7FE8, which is
 * why symbols.txt's 0x56 bytes stop short: the real extent ends at the `rts`
 * at 0x060B800E (the store of v is in the `bf/s` delay slot of the final
 * test).  FUN_060b7c68 and 0x060C556C/0x060C5578 are documented in
 * src/core/batch_13/FUN_060b7c68.c. */
extern void FUN_060b7c68(u32 arg);
extern void FUN_060b82fc(u32 addr);

#define G_060C556C (*(volatile u32 *)0x060C556C)
#define G_060C4754 (*(volatile u32 *)0x060C4754)
#define G_060C4758 0x060C4758u
#define G_060C567C 0x060C567Cu

void FUN_060b7f8e(u32 addr)
{
    s32 idx;
    u32 bit;
    u32 v;

    idx = ((s32)addr - (s32)G_060C4758) >> 4;
    bit = *(volatile u32 *)(G_060C567C + idx * 4) & G_060C556C;
    if (bit == 0) {
        FUN_060b7c68(0x0201u);
        return;
    }
    FUN_060b82fc(addr);
    v = G_060C556C & ~*(volatile u32 *)(G_060C567C + idx * 4);
    G_060C556C = v;
    if (v == 0)
        G_060C4754 = 0;
}
