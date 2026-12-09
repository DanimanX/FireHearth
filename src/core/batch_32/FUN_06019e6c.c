/* ROM 0x06019E6C */
// @func 0x06019E6C DECOMPILED
#include "sh2.h"

#define G_060A4858 (*(u8 *)0x060A4858)
#define G_06056AF0 ((u32 *)0x06056AF0)

extern u32 FUN_060b1b94(u32 index);

void FUN_06019e6c(u32 *param_struct)
{
    u32 *struct_base;
    u32 table_offset;
    u32 table_index;
    u32 table_entry;
    u32 result;
    u32 offset_a;
    u32 offset_b;

    if (G_060A4858) {
        struct_base = param_struct;

        if ((u32)struct_base[0] >= 32u) {
            u8 type_byte = *(u8 *)((u8 *)struct_base + 12);

            if (type_byte == 3) {
                offset_a = 0x06019F4E;
            } else if (type_byte == 4 || type_byte == 5 || type_byte == 6 || type_byte == 8) {
                offset_a = 0x06019F4C;
            } else if (type_byte == 16) {
                offset_a = 0x06019F50;
            } else {
                offset_a = 0x06019F52;
            }

            offset_b = 0x06019F54;

            table_index = (u32)(*(u16 *)((u8 *)struct_base + offset_b));
            table_index = (table_index & 0xFFFF) >> 2;
            table_index = (table_index & 0x3FFF) << 2;
            table_entry = G_06056AF0[table_index];
            result = FUN_060b1b94(table_entry);

            offset_a = *(u32 *)((u8 *)struct_base + 52) - result;
            *(u32 *)((u8 *)struct_base + 52) = offset_a;

            table_index = (u32)(*(u16 *)((u8 *)struct_base + offset_b));
            table_index = (0x06019F56 - (s32)table_index) & 0xFFFF;
            table_index = (table_index & 0xFFFF) >> 2;
            table_index = (table_index & 0x3FFF) << 2;
            table_entry = G_06056AF0[table_index];
            result = FUN_060b1b94((u32)(-(s32)table_entry));

            offset_b = *(u32 *)((u8 *)struct_base + 56) - result;
            *(u32 *)((u8 *)struct_base + 56) = offset_b;
        }
    }
}
