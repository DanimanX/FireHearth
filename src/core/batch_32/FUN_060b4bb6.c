/* ROM 0x060B4BB6 */
// @func 0x060B4BB6 DECOMPILED
#include "sh2.h"

#define G_060C46C8 (*(u32 *)0x060C46C8)
#define G_060B4C52 (*(u16 *)0x060B4C52)
#define G_060B4C54 (*(u16 *)0x060B4C54)
#define G_060B4C56 (*(u16 *)0x060B4C56)

extern u32 FUN_060b48c4(u32, u32, u32);
extern u32 FUN_060b4970(u32, u32);
extern void FUN_060b553a(u32);
extern u32 FUN_06055958(u32, u32);
extern u32 FUN_060b4c60(u32, u32, u32, u32, u32, u32);
extern u32 FUN_060b4954(u32);

s32 FUN_060b4bb6(u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6)
{
    u32 saved_arg5;
    u32 saved_arg6;
    u32 result;
    u32 base;
    u32 offset;
    u32 count;
    u32 stride;
    u32 limit;
    u32 clamped;
    u32 table_base;
    s32 table_index;
    s32 alloc_result;

    saved_arg5 = arg5;
    saved_arg6 = arg6;
    result = FUN_060b48c4(arg1, arg2, arg3);

    if (result == 0) {
        table_base = G_060C46C8;
        offset = G_060B4C52;
        result = *(u32 *)(table_base + offset);
    } else {
        count = 0;
        stride = saved_arg5;
        alloc_result = FUN_060b4970(result, 0);

        if ((s32)alloc_result < 0) {
            FUN_060b553a((u32)-15);
            return -15;
        }

        base = alloc_result;
        offset = base + 12;
        limit = *(u32 *)(offset + 16);
        stride = limit;

        if (stride == 0) {
            stride = G_060B4C54;
            count = G_060B4C56;
        }

        table_index = (s32)arg3;
        count = *(u32 *)(offset + 20) - saved_arg6;

        if (table_index != -1) {
            count = count * stride;
            result = (u32)((s32)count >> 16);
        }

        table_index = table_index + stride - 1;
        clamped = FUN_06055958(count, table_index);

        if ((s32)clamped >= (s32)count) {
            clamped = count;
        }

        result = FUN_060b4c60(result, saved_arg6, arg1, stride, count, clamped);
        alloc_result = FUN_060b4954(result);

        if (alloc_result < 0) {
            FUN_060b553a(0);
        }

        result = alloc_result;
    }

    return result;
}
