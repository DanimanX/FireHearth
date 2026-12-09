/* ROM 0x060AC348 */
// @func 0x060AC348 DECOMPILED
#include "sh2.h"

#define G_060C351C (*(u32 *)0x060C351C)
#define G_060C269C (*(u32 *)0x060C269C)
#define G_060C54D4 (*(u32 *)0x060C54D4)
#define G_060C270C (*(u32 *)0x060C270C)
#define G_060C34E8 (*(u32 *)0x060C34E8)
#define G_060C34F0 (*(u32 *)0x060C34F0)
#define G_060C3514 (*(u32 *)0x060C3514)
#define G_060C278C (*(u32 *)0x060C278C)
#define G_060C34EC (*(u32 *)0x060C34EC)
#define G_060C34F4 (*(u32 *)0x060C34F4)
#define G_060C3518 (*(u32 *)0x060C3518)

extern void FUN_060b656c(void);

void FUN_060ac348(u32 arg_r4, u32 arg_r5, u32 arg_r6)
{
    u32 *dest_a;
    u32 *dest_b;
    u32 flag_val;
    u32 idx;
    u32 *flag_ptr;
    u32 zero;

    dest_a = (u32 *)G_060C351C;
    dest_b = (u32 *)G_060C269C;
    flag_ptr = (u32 *)G_060C54D4;
    flag_val = *flag_ptr;

    if (flag_val) {
        dest_b[0] = arg_r4;
        dest_b[1] = arg_r5;
        dest_b[4] = arg_r4;
        dest_b[5] = arg_r5;
    } else {
        u32 hi_r4 = (u32)((s16)(u16)(arg_r4 >> 16));
        u32 hi_r5 = (u32)((s16)(u16)(arg_r5 >> 16));
        dest_b[0] = arg_r4;
        dest_b[1] = arg_r5;
        dest_b[4] = arg_r4;
        dest_b[5] = arg_r5;
        dest_b[8] = hi_r4;
        dest_b[9] = hi_r5;
    }

    dest_b = (u32 *)G_060C270C;
    dest_b[17] = arg_r4;
    dest_b[18] = arg_r5;

    flag_ptr = (u32 *)G_060C34E8;
    flag_val = *flag_ptr;
    if (!flag_val) {
        flag_ptr = (u32 *)G_060C34F0;
        flag_val = *flag_ptr;
        if (!flag_val) {
            flag_ptr = (u32 *)G_060C3514;
            flag_val = *flag_ptr;
            if (flag_val) {
                goto store_r6_a;
            }
        }
        goto store_r6_a;
    }

    zero = 0;
    *dest_a = zero;

store_r6_a:
    *dest_a = arg_r6;

    flag_val = *dest_a;
    if (!flag_val) {
        return;
    }

    zero = 0;
    arg_r5 = zero;
    arg_r4 = zero;
    FUN_060b656c();
}
