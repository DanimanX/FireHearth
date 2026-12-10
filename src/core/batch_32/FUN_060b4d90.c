/* ROM 0x060B4D90 */
// @func 0x060B4D90 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b553a(s32 code);
extern s32 FUN_060b4a18(s32 *obj);
extern s32 FUN_060b5a1a(s32 *sub);
extern s32 gfs_get_file_info(s32 *obj, s32 count, s32 zero, s32 stack_ptr);
extern s32 FUN_060b55ac(s32 *obj);
extern s32 FUN_060bab3a(s32 *obj);
extern s32 FUN_060bb394(s32 *obj, s32 count, s32 zero);
extern s32 FUN_060bab5a(s32 *obj);

s32 FUN_060b4d90(s32 *obj, s32 param2, s32 param3, s32 param4)
{
    s32 result;
    s32 *sub_base;
    s32 *field12;
    s32 *field20;
    s32 field20_value;
    s32 clamped_count;
    s32 success;
    s32 type_field;
    s32 stack_ptr;
    s32 flags;
    s32 callback_result;

    success = 0;
    result = 0;

    if (obj == 0) {
        result = FUN_060b553a(-11);
        goto done;
    }

    sub_base = obj + 108;
    field12 = obj + 12;
    field20 = (s32 *)(field12 + 5);
    field20_value = *field20;

    FUN_060b4a18(field12);

    clamped_count = field20_value - 0;
    if (clamped_count < param2)
        clamped_count = param2;

    if (clamped_count < 0) {
        result = FUN_060b553a(-17);
        goto done;
    }

    type_field = *(obj + 4);
    if (type_field == 0) {
        FUN_060b5a1a(field12);
        success = 1;
    }

    stack_ptr = (s32)&flags;
    flags = 0;
    *(obj + 4) = 1;
    callback_result = gfs_get_file_info(obj, clamped_count, 0, stack_ptr);

    if (callback_result & 64) {
        FUN_060bab3a(sub_base);
        FUN_060bb394(sub_base, 0, 0);
    } else {
        s32 type_at_52;
        type_at_52 = *(s32 *)((char *)sub_base + 52);
        if (type_at_52 == 0 || type_at_52 == 6) {
            FUN_060bab3a(sub_base);
            FUN_060bb394(sub_base, param3, param4);
            FUN_060bab5a(sub_base);
            success = 1;
        }
    }

    if (success == 0) {
        result = FUN_060b553a(-16);
        goto done;
    }

    FUN_060b55ac(obj);
    *(obj + 8) = 1;
    result = FUN_060b553a(0);

done:
    return result;
}
