/* ROM 0x06032F80 */
// @func 0x06032F80 DECOMPILED
#include "sh2.h"

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_060A1432 (*(volatile u16 *)0x060A1432)

extern void FUN_060af984(void);
extern void FUN_060afb14(u32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

void FUN_06032f80(void)
{
    volatile u16 *dest_word = (volatile u16 *)0x06074430;
    u32 *table_base = (u32 *)0x060A6CE8;
    volatile u8 *counter_byte = (volatile u8 *)0x0607AF8C;
    u32 entry_value;
    s16 word_val;

    *dest_word = 0x000B;

    entry_value = 0x0002038E;
    table_base[(*counter_byte)++] = entry_value;
    *dest_word = 0x2011;

    entry_value = entry_value + 1;
    table_base[(*counter_byte)++] = entry_value;
    *dest_word = 0x4F22;

    entry_value = entry_value + 1;
    table_base[(*counter_byte)++] = entry_value;

    entry_value = entry_value + 1;
    table_base[(*counter_byte)++] = entry_value;
    FUN_060af984();

    entry_value = 0x00020393;
    table_base[(*counter_byte)++] = entry_value;
    G_060A1432 = 0;

    entry_value = entry_value + 2;
    table_base[(*counter_byte)++] = entry_value;
    FUN_060afb14(0);

    entry_value = 0x00020397;
    table_base[(*counter_byte)++] = entry_value;
    FUN_060afbd8();

    entry_value = 0x00020399;
    table_base[(*counter_byte)++] = entry_value;
    FUN_060aeb48();

    entry_value = 0x0002039B;
    table_base[(*counter_byte)++] = entry_value;
    FUN_060aeb48();

    entry_value = 0x0002039D;
    word_val = (s16)0xD31D;
    table_base[(*counter_byte)++] = entry_value;
    *dest_word = (u16)word_val;

    entry_value = entry_value + 1;
    word_val = word_val + 1;
    table_base[(*counter_byte)++] = entry_value;
    *dest_word = (u16)word_val;

    entry_value = entry_value + 1;
    word_val = word_val + 1;
    table_base[(*counter_byte)++] = entry_value;
    *dest_word = (u16)word_val;

    entry_value = entry_value + 1;
    table_base[(*counter_byte)++] = entry_value;
}
