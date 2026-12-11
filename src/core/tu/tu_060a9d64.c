/* Translation unit tu_060a9d64 (0x060A9D64..0x060AA6E8, 2436 bytes) */
#include "sh2.h"

extern void FUN_060aa7e4(void);
extern s32  FUN_060aa840(void);
extern void FUN_060aa8b4(void);
extern void FUN_060aa92e(s32 arg0);
extern void FUN_060aa95c(void);

typedef void (*sys_set_irq_fn)(u32, u32);
typedef void (*sys_chg_imask_fn)(s32, s32);
typedef struct {
    u8 a;
    u8 b;
} pair_t;

/* SMPC INTBACK interrupt handler (retail 0x060AA0F2). */
static void smpc_intback_handler_060aa0f2(void)
{
    u8 ctrl = *(volatile u8 *)0x060C0C96UL;
    *(volatile u8 *)0x20100001UL = (u8)((ctrl & 0x80u) | 0x40u);
}

/* @func 0x060A9D64 DECOMPILED */
void FUN_060a9d64(u8 mode, u16 arg1, u8 arg2, u32 arg3, u8 arg4)
{
    u8 *state;
    u8 *count_ptr;
    u32 *base_ptr;
    volatile u8 *smpc;
    u32 step;
    u8 cur_mode;

    count_ptr = (u8 *)0x060C0C9C;
    base_ptr = (u32 *)0x060C0CA0;
    state = (u8 *)0x060C0C93;

    *(u8 *)0x060C0C91 = 0;
    *(u8 *)0x060C0C7C = 0;
    *(u32 *)0x060C0CF0 = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0xF0;

    smpc = (volatile u8 *)0x20100079;
    smpc[0] = 0;
    smpc[2] = 0;
    smpc[6] = 0;
    smpc[4] = 0;

    *(u8 *)0x060C0C97 = mode;

    cur_mode = *(u8 *)0x060C0C97;

    if (cur_mode == 0) {
        state[0] = 1;
        state[1] = 0;
        *(u8 *)0x060C0C90 = 0;
        (*(sys_set_irq_fn *)0x06000300)(71, (u32)smpc_intback_handler_060aa0f2);
        (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
        FUN_060aa840();
        return;
    } else if (cur_mode == 1) {
        state[0] = 0;
        state[1] = 8;
    } else if (cur_mode == 2) {
        state[0] = 1;
        state[1] = 8;
        *(u8 *)0x060C0CC8 = 0;
    }

    *count_ptr = arg2;
    *(u16 *)0x060C0C9A = arg1;
    *(u8 *)0x060C0C98 = arg4;
    *base_ptr = arg3;
    *(u32 *)0x060C0CA8 = 0;

    if (*count_ptr > 15) {
        state[1] = (u8)(state[1] | 0x50);
    }

    *(u32 *)0x060C0CD8 = 0x060C0CC9U;
    *(u32 *)0x060C0C80 = 0x060C0CC9U + 7U;
    *(u32 *)0x060C0CE8 = 0x060C0CDCU;
    *(u32 *)0x060C0CE4 = 0x060C0CDCU + 4U;

    (*(pair_t **)0x060C0CE4)[0].a = 0xF0;
    (*(pair_t **)0x060C0CE4)[0].b = 0;
    (*(pair_t **)0x060C0CE4)[1].a = 0xF0;
    (*(pair_t **)0x060C0CE4)[1].b = 0;

    *(u32 *)0x060C0CAC = *base_ptr;
    step = (u32)(*count_ptr + 2) * (u32)(*(u16 *)0x060C0C9A);
    *(u32 *)0x060C0CB0 = *base_ptr + step;
    *(u32 *)0x060C0CB8 = *base_ptr + (step << 1);
    *(u8 *)0x060C0C92 = 0;

    FUN_060aa7e4();
    (*(sys_set_irq_fn *)0x06000300)(71, (u32)smpc_intback_handler_060aa0f2);
    (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
    FUN_060aa840();
}

/* @func 0x060A9EFE DECOMPILED */
s32 FUN_060a9efe(u32 *out_per, u32 *out_sys)
{
    u8 mode;

    mode = *(u8 *)0x060C0C97;
    if (mode != 1 && mode != 2) {
        *out_per = 0;
        return 1;
    }

    if ((*(vu8 *)0x20100061 & 0x10U) == 0x10U) {
        *(s32 *)0x060C0CF0 += 1;
        if (*(s32 *)0x060C0CF0 >= 3) {
            *(u8 *)0x060C0C7C = 1;
            *(s32 *)0x060C0CF0 -= 1;
        }
    } else {
        *(u8 *)0x060C0C7C = 0;
        *(s32 *)0x060C0CF0 = 0;
    }

    if (*(s32 *)0x060C0CA8 < (s32)*(u8 *)0x060C0C98) {
        *(s32 *)0x060C0CA8 += 1;
        return 0;
    }
    *(s32 *)0x060C0CA8 = 0;

    if (*(u32 *)0x060C0CA4 == 0 || *(u8 *)0x060C0D00 == 2) {
        *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 + 1);
        if (*(u8 *)0x060C0C91 >= 3) {
            if (*(u8 *)0x060C0D0D == 1) {
                FUN_060aa92e(15);
            }
            if (*(s32 *)0x060C0D04 > 0) {
                *(s32 *)0x060C0CF8 += 1;
            }
            FUN_060aa8b4();
            while (*(s32 *)0x060C0CF8 < 2) {
                (*(pair_t **)0x060C0CE8)[*(s32 *)0x060C0CF8].a = 0xF0;
                (*(pair_t **)0x060C0CE8)[*(s32 *)0x060C0CF8].b = 0;
                *(s32 *)0x060C0CF8 += 1;
            }
            *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 - 1);
        } else {
            FUN_060aa95c();
        }
    } else {
        *(u8 *)0x060C0C91 = 0;
    }

    if (*(u8 *)0x060C0CC8 == 1) {
        *(u8 *)0x060C0C92 = 1;
        *(u32 *)0x060C0CB4 = *(u32 *)0x060C0CD8;
        *(u32 *)0x060C0CD8 = *(u32 *)0x060C0C80;
        *(u32 *)0x060C0C80 = *(u32 *)0x060C0CB4;
    } else {
        *(u8 *)0x060C0C92 = 0;
    }

    *(u32 *)0x060C0CEC = *(u32 *)0x060C0CE8;
    *(u32 *)0x060C0CE8 = *(u32 *)0x060C0CE4;
    *(u32 *)0x060C0CE4 = *(u32 *)0x060C0CEC;

    *(u32 *)0x060C0CB4 = *(u32 *)0x060C0CB0;
    *(u32 *)0x060C0CB0 = *(u32 *)0x060C0CAC;
    *(u32 *)0x060C0CAC = *(u32 *)0x060C0CB4;

    *out_per = *(u32 *)0x060C0CAC;
    *out_sys = *(u32 *)0x060C0CE4;

    FUN_060aa7e4();
    return FUN_060aa840();
}
