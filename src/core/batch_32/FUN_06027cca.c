/* ROM 0x06027CCA */
// @func 0x06027CCA DECOMPILED
#include "sh2.h"

#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0606866C (*(u32 *)0x0606866C)
#define G_06068B11 (*(u8  *)0x06068B11)
#define G_25E00000 (*(u32 *)0x25E00000)

extern u32 FUN_06055e70(u32, u32, u32);
extern u32 FUN_06055db0(u32, u32);
extern u32 FUN_060276bc(u32);

u32 FUN_06027cca(u32 param4, u32 param5, u32 param6)
{
    u32 base_table;
    u32 record_offset;
    u32 record_byte;
    u32 flag_a;
    u32 flag_b;
    u32 mask;
    u32 count;
    u32 masked_param5;
    u32 masked_param6;
    u32 result_a;
    u32 result_b;
    u32 scaled_flag;
    u32 alloc_result;
    u32 product;
    u32 low_product;
    u32 high_product;
    u32 counter;
    u32 table_base;
    u32 index;
    u32 entry_offset;
    u32 entry_value;
    u32 final_result;

    base_table = G_060A14E0;
    record_offset = (u32)(s16)param4 * 76;
    record_byte = base_table + record_offset;

    if (*(u8 *)(record_byte + 2) == 1) {
        flag_a = 4;
    } else {
        flag_a = 2;
    }

    if (*(u8 *)(record_byte + 1) != 0) {
        count = 5;
        mask = 31;
    } else {
        count = 6;
        mask = 63;
    }

    masked_param5 = param5 & mask;
    masked_param6 = param6 & mask;

    result_a = FUN_06055e70(masked_param6, count, masked_param5);
    result_b = FUN_06055e70(masked_param5, count, masked_param6);

    scaled_flag = flag_a << 10;
    alloc_result = FUN_060276bc(scaled_flag);

    product = result_b * flag_a;
    low_product = product;
    high_product = (u32)(((u32)(s32)product) >> 16);

    product = result_a * flag_a;
    low_product += product;
    high_product += (u32)(((u32)(s32)product) >> 16);

    counter = G_060BFBCC;
    counter = counter * 52;
    counter = (u32)(((u32)(s32)counter) >> 16);

    table_base = G_0606866C;
    index = (u32)(s16)param4;
    entry_offset = (u32)(*(u8 *)G_06068B11) << 12;
    entry_offset += index << 8;
    entry_offset += table_base;

    entry_value = *(u32 *)entry_offset;
    entry_value += G_25E00000;

    final_result = high_product;
    final_result += low_product;
    final_result += entry_value;

    return final_result;
}
