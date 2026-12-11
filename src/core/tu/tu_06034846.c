/* Translation unit tu_06034846 (0x06034846..0x06034A68, 546 bytes) */
#include "sh2.h"

extern void FUN_06034a68(void);
extern void FUN_0602c84c(s32 a0, s32 a1, s32 a2);

#define G_TRACE_TAG     (*(u16 *)0x06074430)
#define G_TRACE_IDX     (*(u8  *)0x0607AF8C)
#define G_TRACE_BUF     ((u32  *)0x060A6CE8)
#define G_PAD_HELD      (*(u16 *)0x060A13D0)
#define G_PAD_TRIG      (*(u16 *)0x060A13D2)
#define G_REPEAT_CNT    (*(u16 *)0x060A49C2)
#define G_ACTION_CODE   (*(u16 *)0x060A49C4)
#define G_TOGGLE_FLAG   (*(u8  *)0x060A49C8)
#define G_STATE_49CE    (*(u16 *)0x060A49CE)
#define G_FLAG_49DC     (*(u8  *)0x060A49DC)
#define G_STATE_49E0    (*(u32 *)0x060A49E0)
#define G_CURSOR        (*(s16 *)0x060A49EC)
#define G_MASK_0        (*(u16 *)0x060BFBC8)
#define G_MASK_1        (*(u16 *)0x060BFBCA)

/* @func 0x06034846 DECOMPILED */
void FUN_06034846(void)
{
    G_TRACE_TAG = 1643;
    G_TRACE_BUF[G_TRACE_IDX++] = 0x0002066BUL;

    if ((G_PAD_TRIG & 8) != 0) {
        if (--G_CURSOR < 0) {
            G_CURSOR = 34;
            return;
        }
    }

    if ((G_PAD_TRIG & 4) != 0) {
        if (++G_CURSOR > 34) {
            G_CURSOR = 0;
            return;
        }
    }

    G_TRACE_TAG = 1657;
    G_TRACE_BUF[G_TRACE_IDX++] = 0x00020679UL;
}

/* @func 0x060348B4 DECOMPILED */
void FUN_060348b4(void)
{
    u16 mask;
    u16 trig;
    u16 held;

    mask = (u16)(G_MASK_0 | G_MASK_1 | 0x1FFF);
    trig = (u16)(G_PAD_TRIG & mask);
    held = (u16)(G_PAD_HELD & mask);

    G_TRACE_TAG = 0x0684;
    G_TRACE_BUF[G_TRACE_IDX++] = 0x00020684UL;

    if (trig != 0) {
        G_REPEAT_CNT = 0;
    } else if (held != 0) {
        if (++G_REPEAT_CNT >= 30) {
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

    if ((G_PAD_TRIG & 0x0040) != 0 || (G_PAD_TRIG & 0x0020) != 0 ||
        (G_PAD_TRIG & 0x0080) != 0) {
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
    G_TRACE_BUF[G_TRACE_IDX++] = 0x000206C1UL;
}
