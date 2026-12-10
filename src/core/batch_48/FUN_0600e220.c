/* ROM 0x0600E220 */
// @func 0x0600E220 DECOMPILED
#include "sh2.h"

/* Checks three party/slot entries at 0x060BFC4A (stride 10) against cached
 * values at 0x060A48FC; if dirty and the current state byte at
 * (*(u8 **)0x060A481C)[12] != 8, reloads changed slots via FUN_0600e3a4 and
 * refreshes the three entity descriptors pointed to by 0x060A4828[0..2]. */
extern void FUN_06006a50(void);
extern u32  FUN_0600e3a4(s32 idx, s32 val);
extern void FUN_06006b20(void *ptr);
extern void FUN_0600e438(void);
extern void FUN_0600e4c0(s32 arg);

#define G_LOCK_48F0   (*(volatile u16 *)0x060A48F0)
#define G_SLOTS_FC4A  ((volatile u8  *)0x060BFC4A)
#define G_DIRTY_C770  (*(volatile u8  *)0x0605C770)
#define G_CACHE_48FC  ((volatile u8  *)0x060A48FC)
#define G_STATE_PTR   (*(volatile u8 * volatile *)0x060A481C)
#define G_COUNTER_32  (*(volatile u16 *)0x060A1432)
#define G_BASE_4836   (*(volatile u16 *)0x060A4836)
#define G_TBL_A6E4    ((volatile u8  *)0x0605A6E4)
#define G_TBL_AA90    ((volatile u8  *)0x0609AA90)
#define G_TBL_A6B8    ((volatile u32 *)0x0605A6B8)
#define G_DST_PTRS    ((volatile u8 * volatile *)0x060A4828)

void FUN_0600e220(void)
{
    u32 changed;
    s32 i;
    u16 saved_cnt;
    volatile u8 *dst;

    if (G_LOCK_48F0 != 0) {
        return;
    }

    changed = 0;

    if (G_DIRTY_C770 == 0) {
        for (i = 0; i < 3; i++) {
            if (G_SLOTS_FC4A[i * 10] != G_CACHE_48FC[i]) {
                G_DIRTY_C770 = 1;
            }
        }
    }

    if (G_DIRTY_C770 != 0 && G_STATE_PTR[12] != 8) {
        FUN_06006a50();
        for (i = 0; i < 3; i++) {
            s8 cur = (s8)G_SLOTS_FC4A[i * 10];
            if (cur != (s8)G_CACHE_48FC[i]) {
                changed |= FUN_0600e3a4(i, (s32)cur);
                G_CACHE_48FC[i] = (u8)G_SLOTS_FC4A[i * 10];
            }
        }
        FUN_06006b20((void *)0x060BFBD6);
        G_DIRTY_C770 = 0;
    }

    if (changed == 0) {
        return;
    }

    FUN_0600e438();
    saved_cnt = G_COUNTER_32;
    G_COUNTER_32 = G_BASE_4836;
    FUN_0600e4c0(0);
    G_COUNTER_32 = saved_cnt;

    for (i = 0; i < 3; i++) {
        dst = G_DST_PTRS[i];
        *(volatile u32 *)(dst + 64) = G_TBL_A6B8[i];
        *(volatile u32 *)(dst + 68) = *(volatile u32 *)(G_TBL_AA90 + i * 36 + 8);
        *(volatile u16 *)(dst + 132) = (u16)(*(volatile u16 *)(G_TBL_A6E4 + i * 6) + G_BASE_4836);
        *(volatile u32 *)(dst + 188) = *(volatile u32 *)(G_TBL_AA90 + i * 36 + 16);
    }
}
