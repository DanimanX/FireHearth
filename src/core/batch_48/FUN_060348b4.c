/* ROM 0x060348B4 */
// @func 0x060348B4 DECOMPILED
#include "sh2.h"

/* Processes controller input with key auto-repeat, toggling a flag at
 * 0x060A49C8, triggering menu/action callbacks on buttons 0x20/0x40/0x80 and
 * 0x10, and mapping directional/shoulder bits into an action code at
 * 0x060A49C4. */
extern void FUN_06034a68(void);
extern void FUN_0602c84c(s32 a0, s32 a1, s32 a2);

#define G_PAD_HELD      (*(volatile u16 *)0x060A13D0)
#define G_PAD_TRIG      (*(volatile u16 *)0x060A13D2)
#define G_MASK_0        (*(volatile u16 *)0x060BFBC8)
#define G_MASK_1        (*(volatile u16 *)0x060BFBCA)
#define G_TRACE_TAG     (*(volatile u16 *)0x06074430)
#define G_TRACE_IDX     (*(volatile u8  *)0x0607AF8C)
#define G_TRACE_BUF     ((volatile u32 *)0x060A6CE8)
#define G_REPEAT_CNT    (*(volatile u16 *)0x060A49C2)
#define G_ACTION_CODE   (*(volatile u16 *)0x060A49C4)
#define G_TOGGLE_FLAG   (*(volatile u8  *)0x060A49C8)
#define G_STATE_49CE    (*(volatile u16 *)0x060A49CE)
#define G_FLAG_49DC     (*(volatile u8  *)0x060A49DC)
#define G_STATE_49E0    (*(volatile u32 *)0x060A49E0)

void FUN_060348b4(void)
{
    u16 mask;
    u16 trig;
    u16 held;
    u16 raw_trig;
    u8 idx;

    mask = (u16)(G_MASK_0 | G_MASK_1 | 0x1FFF);
    trig = (u16)(G_PAD_TRIG & mask);
    held = (u16)(G_PAD_HELD & mask);

    G_TRACE_TAG = 0x0684;
    idx = G_TRACE_IDX;
    G_TRACE_IDX = (u8)(idx + 1);
    G_TRACE_BUF[idx] = 0x00020684;

    if (trig != 0) {
        G_REPEAT_CNT = 0;
    } else if (held != 0) {
        G_REPEAT_CNT = (u16)(G_REPEAT_CNT + 1);
        if (G_REPEAT_CNT >= 30) {
            G_REPEAT_CNT = 24;
            trig = held;
        }
    }

    G_ACTION_CODE = 0;

    if ((G_PAD_HELD & 0x0008) != 0 && (trig & 0x0400) != 0) {
        if (G_TOGGLE_FLAG == 0) {
            G_TOGGLE_FLAG = 1;
        } else {
            G_TOGGLE_FLAG = 0;
        }
    }

    raw_trig = G_PAD_TRIG;
    if ((raw_trig & 0x0040) != 0 || (raw_trig & 0x0020) != 0 ||
        (raw_trig & 0x0080) != 0) {
        FUN_06034a68();
        FUN_0602c84c(0, 3, 0);
    }

    if ((G_PAD_TRIG & 0x0010) != 0) {
        if (G_STATE_49CE == 6 && G_STATE_49E0 == 1) {
            G_STATE_49CE = 7;
            G_FLAG_49DC = 1;
            FUN_0602c84c(0, 3, 0);
        }
    }

    if ((trig & 0x0001) != 0) {
        G_ACTION_CODE = 1;
    }
    if ((trig & 0x0002) != 0) {
        G_ACTION_CODE = 2;
    }
    if ((trig & 0x0008) != 0) {
        G_ACTION_CODE = 3;
    }
    if ((trig & 0x0004) != 0) {
        G_ACTION_CODE = 4;
    }
    if ((trig & 0x1000) != 0) {
        G_ACTION_CODE = 5;
    }
    if ((trig & 0x0800) != 0) {
        G_ACTION_CODE = 6;
    }

    G_TRACE_TAG = 0x06C1;
    idx = G_TRACE_IDX;
    G_TRACE_IDX = (u8)(idx + 1);
    G_TRACE_BUF[idx] = 0x000206C1;
}
