/* ROM 0x060306A2 */
// @func 0x060306A2 DECOMPILED
#include "sh2.h"

extern void FUN_06030744(u32, u32);
extern void FUN_060307aa(u32, u32);
extern void FUN_060308a6(u32, u32);
extern s32 FUN_06030eda(void);
extern s32 FUN_06030fbe(void);

/* Three-state tick driven by the 16-bit cell at 0x060A49AC.
 *   pool[0x06030730] = 0x060BFBCC  gate: `mov.w @r2,r3` / `tst` / `bt` out
 *   pool[0x06030734] = 0x060A49AC  state word (r14)
 *   state 0: pool[0x06030724] = 0x060A48E4 and pool[0x06030738] = 0x060A48E6
 *              -> FUN_06030744(*0x060A48E4, *0x060A48E6)
 *            pool[0x06030728] = 0x060A48E0 and pool[0x0603073C] = 0x060A48E2
 *              -> FUN_060307AA(*0x060A48E0, *0x060A48E2)
 *            pool[0x0603072C] = 0x060A48E8 and pool[0x06030740] = 0x060A48EA
 *              -> tail `bra 0x060308A6` = FUN_060308a6(*0x060A48E8,
 *                                                       *0x060A48EA)
 *   state 1: FUN_06030eda(); if non-zero store 2 into the state word
 *   state 3: FUN_06030fbe(); if non-zero store 0 into the state word
 *   state 2 and anything else: nothing (all `cmp/eq` chains end at 0x06030702)
 * The halfword loads are zero-extended into r4/r5, so the helpers take u32. */
#define G_060A49AC (*(u16 *)0x060A49AC)
#define G_060BFBCC (*(u16 *)0x060BFBCC)

void FUN_060306a2(void)
{
    u16 state;

    if (G_060BFBCC == 0)
        return;

    state = G_060A49AC;
    switch (state) {
    case 0:
        FUN_06030744(sh2_rd16(0x060A48E4), sh2_rd16(0x060A48E6));
        FUN_060307aa(sh2_rd16(0x060A48E0), sh2_rd16(0x060A48E2));
        FUN_060308a6(sh2_rd16(0x060A48E8), sh2_rd16(0x060A48EA));
        return;
    case 1:
        if (FUN_06030eda() != 0)
            G_060A49AC = 2;
        return;
    case 3:
        if (FUN_06030fbe() != 0)
            G_060A49AC = 0;
        return;
    default:
        return;
    }
}
