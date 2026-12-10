/* ROM 0x060BD368 */
// @func 0x060BD368 DECOMPILED
#include "sh2.h"

/* Advances the 5-stage CD/GFS state machine stored at offset 0x0348 in the
 * manager struct pointed to by (*(u8 **)0x060C47F8), incrementing *step_cnt
 * on stage transitions. Returns 1 early if a sub-operation is still busy,
 * otherwise returns the current state value. */
extern void FUN_060be3b0(s32 a0, s32 *out_val);
extern void FUN_060bd8ba(void);
extern s32  FUN_060be362(s32 a0, s32 a1);
extern s32  FUN_060be05c(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32  FUN_060bd810(s32 mask);

#define G_MGR_060C47F8 (*(u8 * volatile *)0x060C47F8)

s32 FUN_060bd368(s32 *step_cnt)
{
    u8 *mgr;

    mgr = G_MGR_060C47F8;
    if (*(s32 *)(mgr + 0x0348) == 1) {
        FUN_060be3b0(*(s32 *)(mgr + 0x034C), (s32 *)(mgr + 0x035C));
        (*step_cnt)++;
        FUN_060bd8ba();

        if (FUN_060be362(*(s32 *)(G_MGR_060C47F8 + 0x034C), 0) != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*step_cnt)++;
        *(s32 *)(G_MGR_060C47F8 + 0x0348) = 2;
    }

    mgr = G_MGR_060C47F8;
    if (*(s32 *)(mgr + 0x0348) == 2) {
        if (FUN_060be05c(*(s32 *)(mgr + 0x0350),
                         *(s32 *)(mgr + 0x0354),
                         *(s32 *)(mgr + 0x0358),
                         *(s32 *)(mgr + 0x034C)) != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*step_cnt)++;
        *(s32 *)(G_MGR_060C47F8 + 0x0348) = 3;
    }

    if (*(s32 *)(G_MGR_060C47F8 + 0x0348) == 3) {
        if (FUN_060bd810(256) != 0) {
            *(s32 *)(G_MGR_060C47F8 + 0x0348) = 4;
        }
    }

    mgr = G_MGR_060C47F8;
    if (*(s32 *)(mgr + 0x0348) == 4) {
        if (FUN_060be362(*(s32 *)(mgr + 0x034C), *(s32 *)(mgr + 0x035C)) != 0) {
            return 1;
        }
        (*step_cnt)++;
        *(s32 *)(G_MGR_060C47F8 + 0x0348) = 5;
    }

    if (*(s32 *)(G_MGR_060C47F8 + 0x0348) == 5) {
        if (FUN_060bd810(64) == 1) {
            *(s32 *)(G_MGR_060C47F8 + 0x0348) = 0;
        }
    }

    return *(s32 *)(G_MGR_060C47F8 + 0x0348);
}
