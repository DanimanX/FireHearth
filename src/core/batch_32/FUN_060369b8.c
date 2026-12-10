/* ROM 0x060369B8 */
// @func 0x060369B8 DECOMPILED
#include "sh2.h"

extern void FUN_060aca88(u32 count);
extern void FUN_060af984(void);
extern void FUN_060afb14(u32 arg);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_06036e8c(u32 *base, u32 arg1);
extern void FUN_06007ac8(u32 *ptr, u32 size, u32 arg2);
extern void FUN_060af756(u32 *ptr, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8);
extern void FUN_06006706(u32 *ptr);

#define G_06036AF2 (*(s16 *)0x06036AF2)
#define G_06036AF4 (*(s16 *)0x06036AF4)

void FUN_060369b8(void)
{
    u32 zero = 0;
    u32 *base_ptr;
    u32 *ptr;
    u32 *entry;
    u32 *data_ptr;
    s16 *limit;
    s16 loop_count;
    s16 max_count;
    u32 stride;
    u32 i;

    FUN_060aca88(3);
    FUN_060af984();
    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();
    FUN_06036e8c((u32 *)0x060A8EA0, 0);

    base_ptr = (u32 *)0x060A8EA0;
    stride = (*base_ptr >> 2 << 2) + (u32)base_ptr;
    FUN_06007ac8((u32 *)stride, 16, 0);

    ptr = base_ptr;
    stride = *base_ptr >> 2 << 2;
    max_count = G_06036AF4;
    loop_count = 0;

    do {
        entry = (u32 *)((u32)base_ptr + stride);
        data_ptr = (u32 *)((u32)base_ptr + stride + *(u32 *)(entry + 2));
        FUN_060af756(
            (u32 *)(u32)(u16)entry[1],
            loop_count,
            0,
            (u32)(u16)entry[0],
            (u32)data_ptr,
            (u32)stride
        );
        ptr += 4;
        stride = *ptr >> 2 << 2;
        loop_count++;
    } while (loop_count < max_count);

    FUN_06006706(base_ptr);
}
