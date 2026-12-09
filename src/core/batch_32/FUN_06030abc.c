/* ROM 0x06030ABC */
// @func 0x06030ABC DECOMPILED
#include "sh2.h"

extern void FUN_06030d8a(s32 base, s32 offset, s32 count);

#define HIGH_WORK_RAM (*(u8 *)0x0606C9C2)
#define COUNTER_1     (*(u16 *)0x0606C9C4)
#define TABLE_1       ((u8 *)0x0606C988)
#define TABLE_2       ((u8 *)0x0606C989)
#define COUNTER_2     (*(u16 *)0x0606C9C6)
#define INDEX_2       (*(u16 *)0x0606C9C8)
#define TABLE_3       ((u8 *)0x0606C9A6)
#define COUNTER_3     (*(u16 *)0x0606C9CA)
#define INDEX_3       (*(u16 *)0x0606C9CC)
#define TABLE_4       ((u8 *)0x0606C9B6)

void FUN_06030abc(void)
{
    s32 counter_value;
    s32 table_index;
    s32 table_value;
    s32 reset_value;
    s32 sign_check;
    s32 call_base;
    s32 call_offset;

    /* First counter block */
    counter_value = (s32)(s16)HIGH_WORK_RAM;
    counter_value = counter_value + 1;
    HIGH_WORK_RAM = (u8)counter_value;
    counter_value = (s32)(s16)(u16)counter_value;

    table_index = (s32)(s16)COUNTER_1;
    table_index = table_index << 1;
    table_value = (s32)(s8)TABLE_1[table_index];

    if (counter_value > table_value) {
        reset_value = 0;
        COUNTER_1 = (u16)(reset_value);
        COUNTER_1 = (u16)(reset_value);
    }

    /* Call FUN_06030d8a with TABLE_2 */
    call_base = (s32)(s8)TABLE_2[(s32)(s16)COUNTER_1 << 1] + 44;
    call_offset = 0;
    FUN_06030d8a(call_base, call_offset, 1);

    /* Second counter block */
    counter_value = (s32)(s16)COUNTER_2;
    counter_value = counter_value + 1;
    COUNTER_2 = (u16)counter_value;
    counter_value = (s32)(s16)(u16)counter_value;

    table_index = (s32)(s16)INDEX_2;
    table_index = table_index << 1;
    table_index = table_index + (s32)TABLE_3;
    table_value = (s32)(s8)*((u8 *)table_index);

    if (counter_value > table_value) {
        reset_value = 0;
        INDEX_2 = (u16)(reset_value);
        COUNTER_2 = (u16)(reset_value);
    }

    /* Call FUN_06030d8a with TABLE_3 offset */
    table_index = (s32)(s16)INDEX_2;
    table_index = table_index << 1;
    table_index = table_index + (s32)TABLE_3;
    sign_check = (s32)(s8)*((u8 *)(table_index + 1));

    if (sign_check >= 0) {
        call_base = (s32)(s8)sign_check + 59;
        call_offset = -1;
        FUN_06030d8a(call_base, call_offset, -2);
    }

    /* Third counter block */
    counter_value = (s32)(s16)COUNTER_3;
    counter_value = counter_value + 1;
    COUNTER_3 = (u16)counter_value;
    counter_value = (s32)(s16)(u16)counter_value;

    table_index = (s32)(s16)INDEX_3;
    table_index = table_index << 1;
    table_index = table_index + (s32)TABLE_4;
    table_value = (s32)(s8)*((u8 *)table_index);

    if (counter_value > table_value) {
        reset_value = 0;
        INDEX_3 = (u16)(reset_value);
        COUNTER_3 = (u16)(reset_value);
    }

    /* Call FUN_06030d8a with TABLE_4 offset */
    table_index = (s32)(s16)INDEX_3;
    table_index = table_index << 1;
    table_index = table_index + (s32)TABLE_4;
    sign_check = (s32)(s8)*((u8 *)(table_index + 1));

    if (sign_check >= 0) {
        call_base = (s32)(s8)sign_check + 60;
        call_offset = 8;
        FUN_06030d8a(call_base, call_offset, 5);
    }
}
