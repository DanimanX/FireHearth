/* ROM 0x060B9360 */
// @func 0x060B9360 DECOMPILED
#include "sh2.h"

#define G_060B9410 (*(u16 *)0x060B9410)
#define G_060B9412 (*(u16 *)0x060B9412)

extern u32 FUN_060bfa78(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_06055a0c(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060bf980(u32 a, u32 b, u32 c, u32 d);

void FUN_060b9360(u32 *param_1)
{
    u32 *struct_base;
    u32 field_38;
    u32 field_54;
    u32 field_6C;
    u32 field_7C;
    u32 field_70;
    u32 result;
    u32 local_0;
    u32 local_4;
    u32 local_8;
    u32 local_c;
    u32 multiplier;
    u32 shifted;

    struct_base = (u32 *)(*param_1);
    field_38 = *(u32 *)((u8 *)struct_base + G_060B9410);
    field_54 = *(u32 *)((u8 *)struct_base + 52);
    field_6C = *(u32 *)((u8 *)struct_base + 108);
    if ((s32)field_6C < 0)
        return;
    field_7C = *(u32 *)((u8 *)struct_base + G_060B9412);
    if (field_7C == 0)
        return;

    if (*(u8 *)((u8 *)field_38 + 38) == 8)
        multiplier = 1;
    else
        multiplier = 2;

    field_70 = *(u32 *)((u8 *)struct_base + 124);
    result = FUN_06055a0c(field_70, multiplier, 15, 0);

    local_0 = result;
    local_4 = 0;
    local_8 = 0;
    local_c = 0;
    FUN_060bf980(local_0, local_4, local_8, local_c);

    if (local_c < result)
        return;

    *(u32 *)((u8 *)struct_base + G_060B9412) = 1;

    if (result <= local_4) {
        if (*(u8 *)((u8 *)field_38 + 37) == 1) {
            shifted = result >> 1;
            FUN_060bfa78(shifted, 0, local_8, shifted);
        } else {
            shifted = result >> 1;
            FUN_060bfa78(shifted, 0, local_0, shifted);
        }
        FUN_060bfa78(result, 0, local_0, result);
    } else {
        if (*(u8 *)((u8 *)field_38 + 37) == 1) {
            shifted = result >> 1;
            FUN_060bfa78(shifted, 0, local_8, shifted);
        }
        shifted = local_4 >> 1;
        FUN_060bfa78(shifted, 0, local_0, shifted);

        local_0 = *(u32 *)((u8 *)struct_base + 32);
        result = result - local_4;
        shifted = *(u32 *)((u8 *)struct_base + 112) >> 1;
        shifted = shifted << 1;
        shifted = shifted + *(u32 *)((u8 *)struct_base + 32);
        local_8 = shifted;

        if (*(u8 *)((u8 *)field_38 + 37) == 1) {
            FUN_060bfa78(result, 0, local_8, result);
        }
        shifted = result >> 1;
        FUN_060bfa78(shifted, 0, local_0, shifted);
        FUN_060bfa78(result, 0, local_0, result);
    }
}
