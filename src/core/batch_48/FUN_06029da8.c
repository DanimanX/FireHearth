/* ROM 0x06029DA8 */
// @func 0x06029DA8 DECOMPILED
#include "sh2.h"

/* Initializes the 512-entry palette/tile buffer at 0x0608F0A8 to 0x8000,
 * invokes FUN_06029d1a for up to four active channel flags at 0x060A16B8,
 * matches `arg1` against stage tables via FUN_0602816a, loads 256 entries via
 * FUN_06007ac8, and clears bit 15 across 0x0608F0A8. */
extern void FUN_06029d1a(s16 a0, s16 a1, void *dst);
extern s16  FUN_0602816a(void *entry, void *arg1);
extern void FUN_06007ac8(s32 a0, s32 a1, u32 a2);

#define G_BUF_F0A8    ((volatile u16 *)0x0608F0A8)
#define G_DST_C21A    ((volatile u8  *)0x0609C21A)
#define G_FLAGS_16B8  ((volatile s16 *)0x060A16B8)
#define G_VALS_16C2   ((volatile s16 *)0x060A16C2)
#define G_STAGE_ID    (*(volatile s16 *)0x060BFBCC)
#define G_STAGE_TBL   ((volatile u8  *)0x06068B0C)
#define G_IDX_174C    (*(volatile s16 *)0x060A174C)
#define G_BASE_14E0   ((volatile u8  *)0x060A14E0)
#define G_OUT_174E    ((volatile s16 *)0x060A174E)
#define G_SLOT_16E0   (*(volatile s8  *)0x060A16E0)
#define G_CFG_C048    ((volatile s16 *)0x0609C048)
#define G_LIST_CA1A   ((volatile u8  *)0x0609CA1A)
#define G_COUNTS_CCAE ((volatile s16 *)0x0609CCAE)
#define G_BASE_9BB8   (*(volatile u32 *)0x06069BB8)

void FUN_06029da8(s16 arg0, void *arg1, s16 arg2)
{
    s32 i;
    s16 stage;
    u8 *stage_tbl;
    s16 mode;
    s8 slot;
    u16 found;
    s16 cnt;
    u8 *entry;

    for (i = 0; i < 512; i++) {
        G_BUF_F0A8[i] = 0x8000;
    }

    for (i = 0; i < 4; i++) {
        if (G_FLAGS_16B8[i] == 1) {
            stage = G_STAGE_ID;
            FUN_06029d1a(*(volatile s16 *)(G_STAGE_TBL + (s32)(s16)(stage * 52) + 6 + i * 2),
                         G_VALS_16C2[i],
                         (void *)(G_DST_C21A + i * 512));
        }
    }

    stage = G_STAGE_ID;
    stage_tbl = *(u8 * volatile *)(G_STAGE_TBL + (s32)(s16)(stage * 52) + 20);
    if (FUN_0602816a(stage_tbl + (s32)G_IDX_174C * 10, arg1) == 1) {
        G_OUT_174E[(s32)arg2 * 4 + 1] = *(volatile s16 *)(G_BASE_14E0 + 0x013A);
        slot = G_SLOT_16E0;
        if (slot != -1 && G_CFG_C048[4] != 0 && G_CFG_C048[5] != 0) {
            G_OUT_174E[(s32)arg2 * 4 + (s32)slot] = *(volatile s16 *)(G_BASE_14E0 + 0x013A);
        }
        mode = 1;
    } else {
        mode = 0;
    }

    found = 0;
    cnt = G_COUNTS_CCAE[mode];
    entry = (u8 *)(G_LIST_CA1A + (s32)(s16)(mode * 0x014A));
    while (cnt != 0) {
        cnt--;
        if (FUN_0602816a(entry, arg1) == 1) {
            found = *(u16 *)(entry + 8);
            break;
        }
        entry += 10;
    }

    FUN_06007ac8((s32)arg0 << 8, 256, G_BASE_9BB8 + ((u32)found << 9));

    for (i = 0; i < 512; i++) {
        G_BUF_F0A8[i] = (u16)(G_BUF_F0A8[i] & 0x7FFF);
    }
}
