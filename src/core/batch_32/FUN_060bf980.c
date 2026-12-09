/* ROM 0x060BF980 */
// @func 0x060BF980 DECOMPILED
#include "sh2.h"

#define G_060BFA30 (*(u16 *)0x060BFA30)
#define G_060BFA32 (*(u16 *)0x060BFA32)
#define G_060BFA34 (*(u16 *)0x060BFA34)
#define G_060BFA36 (*(u16 *)0x060BFA36)

void FUN_060bf980(u32 *out_ptr, u32 *out_b, u32 *out_c, u32 *out_d, u32 *obj)
{
    u32 *base;
    u32 *sub_a;
    u32 *sub_b;
    u32 computed;
    u32 field_38;
    u32 offset_val;
    u32 diff;
    u32 result;

    base = *(u32 **)((u8 *)obj + G_060BFA30);
    sub_a = (u32 *)((u8 *)obj + G_060BFA32 + 52);
    sub_b = (u32 *)((u8 *)obj + G_060BFA34 + 52);

    computed = *(u32 *)sub_a;
    computed <<= 8;
    computed <<= 2;
    computed <<= 2;
    computed += *(u32 *)sub_b;

    field_38 = *(u8 *)((u8 *)base + 38);

    if (field_38 == 8) {
        offset_val = 0;
        diff = *(u32 *)((u8 *)obj + G_060BFA36) - computed;
    } else {
        offset_val = 0;
        diff = *(u32 *)((u8 *)obj + G_060BFA36) - computed;
        diff <<= 1;
    }

    result = *(u32 *)((u8 *)obj + 112) - diff;

    if ((s32)result < 0) {
        *out_ptr = result;
        *out_b = offset_val;
        *out_c = offset_val;
        *out_d = offset_val;
    } else {
        u32 val_120 = *out_ptr;
        u32 sum = val_120 + *(u32 *)((u8 *)obj + 120);
        u32 val_116 = *(u32 *)((u8 *)obj + 116);

        if (sum > val_116) {
            val_120 = *(u32 *)((u8 *)obj + 116) - *(u32 *)((u8 *)obj + 120);
        }

        *out_b = val_120;
        *out_c = *(u32 *)((u8 *)obj + 120);
        *out_d = (*(u32 *)((u8 *)obj + 112) >> 1 << 1) + *(u32 *)((u8 *)obj + 120);
    }
}
