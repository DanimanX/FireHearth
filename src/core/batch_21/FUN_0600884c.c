/* ROM 0x0600884C */
// @func 0x0600884C DECOMPILED
#include "sh2.h"

/* Walks the record list selected by the signed word at 0x060BFBCC (pool
 * 0x06008964 = 0x060BFBCC, read with `mov.w @r13,r14` so it is sign
 * extended, then `shll2` = *4) through the pointer table at 0x06057B60
 * (pool 0x06008968 = 0x06057B60, `mov.l @(r0,r14),r14`).
 *
 * A null pointer ends the routine immediately (0x060088BA epilogue).
 * Otherwise four set-up calls run first, then the loop at 0x060088A2:
 *
 *   mov.w @r14,r3 / cmp/pz r3 / bt body   -> loop while rec->[0] >= 0
 *   body: bsr 0x060088C4 (delay `mov.w @r14,r4`), result kept in r12
 *         bsr 0x060091A2 (delay `mov.w @r14,r4`); non-zero -> skip the record
 *         bsr 0x060088EA (delay `mov.w @r14,r4`), result -> r13
 *         bsr 0x06008958 (delay `mov r0,r5`, so arg2 = the 0x060088EA result)
 *             with r4 = rec->[0]; result in r0, then `mov r0,r4`
 *         mov.l r12,@(28,r4)               -> store into that record
 *   add #12,r14                            -> 12-byte record stride
 *
 * The set-up calls are FUN_06006B20(0x060BFBCC+10 = 0x060BFBD6),
 * FUN_06026614((s16)*(u16 *)0x060BFBCC), FUN_06006A50(), and
 * FUN_06006B20(0x060A75A8) (pool 0x06008978). The epilogue repeats
 * FUN_06006A50() and then tail-jumps to FUN_06026660 (pool 0x0600897C) with
 * a dead r4, which is why no argument is passed here. */
extern void FUN_06006b20(u32 p);
extern void FUN_06026614(u32 index);
extern void FUN_06006a50(void);
extern u32 FUN_060088c4(u32 index);
extern u32 FUN_060091a2(u32 index);
extern u8 *FUN_060088ea(u32 index);
extern u32 FUN_06008958(u32 index, u8 *rec);
extern void FUN_06026660(void);

#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFBD6 0x060BFBD6u
#define G_060A75A8 0x060A75A8u

void FUN_0600884c(void)
{
    u8 *rec = *(u8 **)(0x06057B60u + (s32)G_060BFBCC * 4);

    if (rec == 0)
        return;
    FUN_06006b20(G_060BFBD6);
    FUN_06026614((u32)G_060BFBCC);
    FUN_06006a50();
    FUN_06006b20(G_060A75A8);
    while (*(s16 *)rec >= 0) {
        u32 slot = FUN_060088c4((u32)*(s16 *)rec);

        if (FUN_060091a2((u32)*(s16 *)rec) == 0) {
            u32 entry = FUN_06008958((u32)*(s16 *)rec,
                                     FUN_060088ea((u32)*(s16 *)rec));

            *(vu32 *)(entry + 28) = slot;
        }
        rec += 12;
    }
    FUN_06006a50();
    FUN_06026660();
}
