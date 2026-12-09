/* ROM 0x0601BB44 */
// @func 0x0601BB44 DECOMPILED
#include "sh2.h"

#define G_0601BBC2 (*(u16 *)0x0601BBC2)
#define G_0601BBD0 (*(u32 *)0x0601BBD0)
#define G_0601BBD4 (*(u32 *)0x0601BBD4)
#define G_0601BBD8 (*(u32 *)0x0601BBD8)

/* Looks up a value from a table indexed by a signed byte,
   clamping the result to 0 or 100 based on range checks. */
void FUN_0601bb44(u8 *param_base)
{
    s32 index_byte;
    s32 table_value;
    s32 result;
    u16 *table_a;
    u16 *table_b;
    u32 *table_c;
    u16 saved_value;

    index_byte = (s8)param_base[G_0601BBC2];

    if (index_byte == 2) {
        return;
    }

    table_value = (s16)param_base[82];

    if (table_value < 0) {
        goto clamp_path;
    }

    table_a = (u16 *)G_0601BBD0;
    if ((s32)table_a[index_byte] > table_value) {
        goto in_range;
    }

    table_b = (u16 *)G_0601BBD4;
    if ((s32)table_b[index_byte] > table_value) {
        goto in_range;
    }

    goto clamp_path;

in_range:
    result = 0;
    param_base[100] = (u8)result;
    return;

clamp_path:
    table_a = (u16 *)G_0601BBD0;
    saved_value = table_value;
    table_value = (s32)((s16)saved_value - (s16)table_a[index_byte]);
    table_c = (u32 *)G_0601BBD8;
    result = (s32)table_c[table_value];
    param_base[100] = (u8)result;
}
