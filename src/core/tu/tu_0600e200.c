/* Translation unit tu_0600e200 (0x0600E200..0x0600E4C0, 704 bytes) */
#include "sh2.h"

extern void FUN_06006a50(void);
extern void FUN_06006b20(void *ptr);
extern s32  FUN_060067f0(u32 a, u32 b);
extern void FUN_0600e4c0(s32 arg);
extern void FUN_060af91c(u16 v);
extern s32  mkr_strncmp(const u8 *a, const u8 *b, u32 n);

s32  FUN_0600e3a4(s32 idx, s8 val);
void FUN_0600e3f6(void);
void FUN_0600e416(void);
void FUN_0600e438(void);

typedef struct {
    s8 f00;
    u8 pad[9];
} SlotRec10;

typedef struct {
    u8 *a;
    u8 *b;
} PairRec8;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u8  pad[16];
} Entry36;

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
} Entry6;

#define G_SLOTS_FC4A  ((SlotRec10 *)0x060BFC4A)
#define G_LOCK_48F0   (*(u16 *)0x060A48F0)
#define G_DIRTY_C770  (*(u8  *)0x0605C770)
#define G_CACHE_48FC  ((s8  *)0x060A48FC)
#define G_STATE_PTR   (*(s8 **)0x060A481C)
#define G_COUNTER_32  (*(u16 *)0x060A1432)
#define G_BASE_4836   (*(u16 *)0x060A4836)
#define G_DELTA_4838  (*(u16 *)0x060A4838)
#define G_TBL_A6E4    ((Entry6  *)0x0605A6E4)
#define G_TBL_AA90    ((Entry36 *)0x0609AA90)
#define G_TBL_A6B8    ((u32 *)0x0605A6B8)
#define G_DST_PTRS    ((u8 **)0x060A4828)
#define G_PAIRS_A6C4  ((PairRec8 *)0x0605A6C4)
#define G_MSG_C771    ((u8 *)0x0605C771)

/* ROM 0x0600E200 */
// @func 0x0600E200 DECOMPILED
void FUN_0600e200(void)
{
    SlotRec10 *rec = G_SLOTS_FC4A;

    FUN_0600e3a4(0, rec[0].f00);
    FUN_0600e3a4(1, rec[1].f00);
    FUN_0600e3a4(2, rec[2].f00);
}

/* ROM 0x0600E220 */
// @func 0x0600E220 DECOMPILED
void FUN_0600e220(void)
{
    s32 changed;
    s32 i;
    u16 saved_cnt;

    if (G_LOCK_48F0 != 0) {
        return;
    }

    changed = 0;

    if (G_DIRTY_C770 == 0) {
        for (i = 0; i < 3; i++) {
            if (G_SLOTS_FC4A[i].f00 != G_CACHE_48FC[i]) {
                G_DIRTY_C770 = 1;
            }
        }
    }

    if (G_DIRTY_C770 != 0 && G_STATE_PTR[12] != 8) {
        FUN_06006a50();
        for (i = 0; i < 3; i++) {
            s8 *p = (s8 *)0x060BFC4A + (s8)(i * 10);
            if (*p != G_CACHE_48FC[i]) {
                changed |= FUN_0600e3a4(i, *p);
                G_CACHE_48FC[i] = *p;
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
        *(u32 *)(G_DST_PTRS[i] + 64) = G_TBL_A6B8[i];
        *(u32 *)(G_DST_PTRS[i] + 68) = G_TBL_AA90[i].f08;
        *(u16 *)(G_DST_PTRS[i] + 132) = (u16)(G_TBL_A6E4[i].f00 + G_BASE_4836);
        *(u32 *)(G_DST_PTRS[i] + 188) = G_TBL_AA90[i].f10;
    }
}

/* ROM 0x0600E3A4 */
// @func 0x0600E3A4 DECOMPILED
s32 FUN_0600e3a4(s32 idx, s8 val)
{
    u8 v = (u8)(val + 48);

    G_PAIRS_A6C4[idx].a[3] = v;

    if (mkr_strncmp(G_PAIRS_A6C4[idx].a, G_PAIRS_A6C4[idx].b, 4) == 0) {
        return 0;
    }

    G_MSG_C771[6] = (u8)(idx + 48);
    G_MSG_C771[7] = v;
    FUN_060067f0((u32)G_MSG_C771, (u32)G_PAIRS_A6C4[idx].b);

    return 1;
}

/* ROM 0x0600E3F6 */
// @func 0x0600E3F6 DECOMPILED
void FUN_0600e3f6(void)
{
    (*(volatile u16 *)0x060A4836) = (*(volatile u16 *)0x060A1432);
    FUN_0600e4c0(1);
    (*(volatile u16 *)0x060A4838) = (*(volatile u16 *)0x060A1432) - (*(volatile u16 *)0x060A4836);
}

/* ROM 0x0600E416 (unlisted retail gap helper) */
void FUN_0600e416(void)
{
    u16 saved = G_COUNTER_32;
    G_COUNTER_32 = G_BASE_4836;
    FUN_0600e4c0(0);
    G_COUNTER_32 = saved;
}

/* ROM 0x0600E438 */
// @func 0x0600E438 DECOMPILED
void FUN_0600e438(void)
{
    u16 i = G_BASE_4836;

    for (;;) {
        if ((s32)i >= (s32)G_BASE_4836 + (s32)G_DELTA_4838) {
            break;
        }
        FUN_060af91c(i);
        i++;
    }
}
