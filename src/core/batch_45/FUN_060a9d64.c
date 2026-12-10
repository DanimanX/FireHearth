/* ROM 0x060A9D64 */
// @func 0x060A9D64 DECOMPILED
#include "sh2.h"

extern void FUN_060aa7e4(void);
extern void FUN_060aa840(void);

typedef void (*sys_set_irq_fn)(u32, u32);
typedef void (*sys_chg_imask_fn)(s32, s32);

void FUN_060a9d64(u8 mode, u16 arg1, u8 arg2, u32 arg3, u8 arg4)
{
    volatile u8 *state;
    volatile u8 *count_ptr;
    volatile u32 *base_ptr;
    volatile u8 *smpc;
    volatile u8 *buf;
    u32 step;
    u8 cur_mode;

    count_ptr = (volatile u8 *)0x060C0C9C;
    base_ptr = (volatile u32 *)0x060C0CA0;
    state = (volatile u8 *)0x060C0C93;

    *(volatile u8 *)0x060C0C91 = 0;
    *(volatile u8 *)0x060C0C7C = 0;
    *(volatile u32 *)0x060C0CF0 = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0xF0;

    smpc = (volatile u8 *)0x20100079;
    smpc[0] = 0;
    smpc[2] = 0;
    smpc[6] = 0;
    smpc[4] = 0;

    *(volatile u8 *)0x060C0C97 = mode;
    cur_mode = *(volatile u8 *)0x060C0C97;

    if (cur_mode == 0) {
        state[0] = 1;
        state[1] = 0;
        *(volatile u8 *)0x060C0C90 = 0;
        (*(sys_set_irq_fn *)0x06000300)(71, 0x060AA0F2U);
        (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
        FUN_060aa840();
        return;
    } else if (cur_mode == 1) {
        state[0] = 0;
        state[1] = 8;
    } else if (cur_mode == 2) {
        state[0] = 1;
        state[1] = 8;
        *(volatile u8 *)0x060C0CC8 = 0;
    }

    *count_ptr = arg2;
    *(volatile u16 *)0x060C0C9A = arg1;
    *(volatile u8 *)0x060C0C98 = arg4;
    *base_ptr = arg3;
    *(volatile u32 *)0x060C0CA8 = 0;

    if (*count_ptr > 15) {
        state[1] = (u8)(state[1] | 0x50);
    }

    *(volatile u32 *)0x060C0CD8 = 0x060C0CC9U;
    *(volatile u32 *)0x060C0C80 = 0x060C0CC9U + 7U;
    *(volatile u32 *)0x060C0CE8 = 0x060C0CDCU;
    *(volatile u32 *)0x060C0CE4 = 0x060C0CDCU + 4U;

    buf = *(volatile u8 *volatile *)0x060C0CE4;
    buf[0] = 0xF0;
    buf[1] = 0;
    buf[2] = 0xF0;
    buf[3] = 0;

    *(volatile u32 *)0x060C0CAC = *base_ptr;
    step = (u32)(*count_ptr + 2) * (u32)(*(volatile u16 *)0x060C0C9A);
    *(volatile u32 *)0x060C0CB0 = *base_ptr + step;
    *(volatile u32 *)0x060C0CB8 = *base_ptr + (step << 1);
    *(volatile u8 *)0x060C0C92 = 0;

    FUN_060aa7e4();
    (*(sys_set_irq_fn *)0x06000300)(71, 0x060AA0F2U);
    (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
    FUN_060aa840();
}
