/* ROM 0x0602A90E */
// @func 0x0602A90E DECOMPILED
#include "sh2.h"

/* Re-issues the pending attribute table: copies the table in 0x0609CD08 into
 * 0x0609CD0C, submits it through FUN_0602a810 and then clears the busy flag.
 *
 * Evidence:
 *   pool 0x0602A94C = 0x0609C1EC (HIGH_WORK_RAM) is the busy flag; the whole
 *   body is guarded by `cmp/eq #1,r0` (r14 = 0 is loaded in the bf/s delay
 *   slot and is zero on every path).
 *   The count word is `mov.w @r12,r2` with pool 0x0602A954 = 0x0609CCF6
 *   (sign-extended load, compared signed against `exts.w r5,r3`).
 *   The copy loop at 0x0602A95C: source `*(u32 *)0x0609CD08` (`mov.l @r13,r3`,
 *   pool 0x0602A958 = 0x0609CD08) plus the byte offset r4, destination
 *   pool 0x0602A950 = 0x0609CD0C (`mov.l r1,@r2` with r2 = r4 + r7).
 *   pool 0x0602A940 = 0x0608F0A4 and pool 0x0602A948 = 0x0608F0A6 are both
 *   cleared before the copy.
 *   The submit call: r7 = `*(u32 *)0x0609CD00` (pool 0x0602AAB0), r6 =
 *   `*(u32 *)0x0609CCFC` (pool 0x0602AAB4), r5 = `*(u32 *)0x0609CCF8` (pool
 *   0x0602AAB8), r4 = `mov.w @r12,r4`, and the two pushed words are
 *   `*(u32 *)0x0609CD04` (pool 0x0602AAAC, pushed last, so it is argument 5)
 *   then `*(u32 *)0x0609CD08` (argument 6).  bsr target 0x0602A810.
 *   pool 0x0602AAC0 = 0x06007BAC -> FUN_06007bac() takes no arguments; the
 *   halfword 1 is stored to 0x0608F0A4 in that jsr's delay slot.
 *   Finally 0x0609C1EC (pool 0x0602AAC4) is cleared on both paths. */
extern u32 FUN_0602a810(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void FUN_06007bac(void);

#define G_0609C1EC (*(vu16 *)0x0609C1EC)
#define G_0608F0A4 (*(vu16 *)0x0608F0A4)
#define G_0608F0A6 (*(vu16 *)0x0608F0A6)

void FUN_0602a90e(void)
{
    s32 i;
    s32 n;

    if (G_0609C1EC == 1) {
        G_0608F0A4 = 0;
        G_0608F0A6 = 0;

        n = *(s16 *)0x0609CCF6;
        for (i = 0; (s16)i < n; i++)
            *(u16 *)(0x0609CD0C + 2 * i) =
                *(u16 *)(*(u32 *)0x0609CD08 + 2 * i);

        FUN_0602a810(*(u16 *)0x0609CCF6, *(u32 *)0x0609CCF8,
                     *(u32 *)0x0609CCFC, *(u32 *)0x0609CD00,
                     *(u32 *)0x0609CD04, *(u32 *)0x0609CD08);

        FUN_06007bac();
        G_0608F0A4 = 1;
    }

    G_0609C1EC = 0;
}
