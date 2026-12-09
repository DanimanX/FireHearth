/* ROM 0x06027754 */
// @func 0x06027754 DECOMPILED
#include "sh2.h"

#define G_060A14E5 (*(u8  *)0x060A14E5)
#define G_0609C114 (*(u32 *)0x0609C114)
#define G_0609C204 (*(u32 *)0x0609C204)
#define G_060A16EC (*(u32 *)0x060A16EC)
#define G_060A47A8 (*(s16 *)0x060A47A8)
#define G_060A16E4 (*(u32 *)0x060A16E4)
#define G_060A16F0 (*(u32 *)0x060A16F0)
#define G_060A16E8 (*(u32 *)0x060A16E8)
#define G_25E00000 ((u32)0x25E00000)
#define G_0609BF5C (*(u32 *)0x0609BF5C)
#define G_060A14EA (*(u32 *)0x060A14EA)

extern u32 FUN_06026dac(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 FUN_06027150(u32 a, u32 b, u32 c, u32 d, u32 e);

void FUN_06027754(u32 index, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8)
{
    u32 base_a14e5 = (u32)&G_060A14E5;
    u32 base_9c114 = (u32)&G_0609C114;
    u32 base_9c204 = (u32)&G_0609C204;
    u32 base_a16f0 = (u32)&G_060A16F0;
    u32 base_a16e8 = (u32)&G_060A16E8;
    u32 base_a16e4 = (u32)&G_060A16E4;
    u32 base_9bf5c = (u32)&G_0609BF5C;
    u32 base_a14ea = (u32)&G_060A14EA;
    u32 scaled_index;
    u32 table_base;
    u32 table_entry;
    u32 flag_value;
    s16 sentinel;
    u32 result;
    u32 output_value;
    u32 output_ptr;
    u32 output_index;

    scaled_index = index * 76;
    table_base = base_9c204 + (scaled_index << 2);
    table_entry = *(u32 *)(base_a14e5 + scaled_index) - 16;

    flag_value = *(u8 *)(base_a14e5 + (s16)(scaled_index & 0xFFFF));

    if (flag_value == 1) {
        output_value = *(u32 *)base_a16e8 + *(u32 *)base_a16f0;
        output_ptr = output_value;
        *(u32 *)table_base = output_value;
        output_value += G_25E00000;
    } else {
        sentinel = G_060A47A8;
        if (sentinel == -1) {
            *(u32 *)table_base = (u32)(s16)sentinel;
        } else {
            *(u32 *)table_base = *(u32 *)base_a16e4 + *(u32 *)base_a16e4;
        }
        output_ptr = table_entry;
        output_value = *(u32 *)(base_9c204 + (scaled_index << 2)) + G_25E00000;
    }

    FUN_06026dac(arg4, arg5, output_ptr, arg7, arg8);

    output_index = base_9c204 + (scaled_index << 2);
    output_value = *(u32 *)base_a14ea + scaled_index;
    result = FUN_06027150(0, *(u32 *)output_index, *(u32 *)(base_9bf5c + (scaled_index << 2)), arg6, arg7);

    if ((scaled_index & 0xFFFF) == 4) {
        *(u16 *)base_a14ea = (u16)(result | *(u16 *)base_a14ea);
    } else {
        *(u32 *)base_a16f0 = *(u32 *)base_a16f0 + table_entry;
    }
}
