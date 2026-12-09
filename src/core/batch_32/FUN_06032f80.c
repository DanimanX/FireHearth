/* ROM 0x06032F80 */
// @func 0x06032F80 DECOMPILED
#include "sh2.h"

#define G_06074430 (*(u16 *)0x06074430)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060A1432 (*(u16 *)0x060A1432)

extern void FUN_060af984(void);
extern void FUN_060afb14(void);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

void FUN_06032f80(void)
{
    u16 *dest_word = (u16 *)0x06074430;
    u32 *table_base = (u32 *)0x060A6CE8;
    u8 *counter_byte = (u8 *)0x0607AF8C;
    u32 table_index;
    u32 entry_value;
    u16 word_val;

    word_val = *(u16 *)0x0603309c;
    *dest_word = word_val;

    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    entry_value = 0x0002038E;
    table_base[table_index] = entry_value;

    word_val = *(u16 *)0x0603309e;
    *dest_word = word_val;

    table_index = *counter_byte;
    entry_value = entry_value + 1;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    word_val = *(u16 *)0x060330a0;
    *dest_word = word_val;

    table_index = *counter_byte;
    entry_value = entry_value + 1;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    entry_value = entry_value + 1;
    FUN_060af984();
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    word_val = 0;
    entry_value = 0x00020393;
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    G_060A1432 = word_val;

    entry_value = entry_value + 2;
    FUN_060afb14();
    table_index = *counter_byte;
    table_base[table_index] = entry_value;
    *counter_byte = table_index + 1;

    entry_value = 0x00020397;
    FUN_060afbd8();
    table_index = *counter_byte;
    table_base[table_index] = entry_value;
    *counter_byte = table_index + 1;

    entry_value = 0x00020399;
    FUN_060aeb48();
    table_index = *counter_byte;
    table_base[table_index] = entry_value;
    *counter_byte = table_index + 1;

    entry_value = 0x0002039B;
    FUN_060aeb48();
    table_index = *counter_byte;
    table_base[table_index] = entry_value;
    *counter_byte = table_index + 1;

    entry_value = 0x0002039D;
    word_val = *(u16 *)0x060330a2;
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    *dest_word = word_val;

    entry_value = entry_value + 1;
    word_val = word_val + 1;
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    *dest_word = word_val;

    entry_value = entry_value + 1;
    word_val = word_val + 1;
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;

    *dest_word = word_val;

    entry_value = entry_value + 1;
    table_index = *counter_byte;
    *counter_byte = table_index + 1;
    table_index &= 0xFF;
    table_base[table_index] = entry_value;
}
