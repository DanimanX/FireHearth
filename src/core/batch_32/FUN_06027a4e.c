/* ROM 0x06027A4E */
// @func 0x06027A4E DECOMPILED
#include "sh2.h"

extern void FUN_06055958(void);

#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_06068B0C (*(u32 *)0x06068B0C)
#define G_06068B11 (*(u32 *)0x06068B11)
#define G_0606866C (*(u32 *)0x0606866C)
#define G_060A16F4 (*(u32 *)0x060A16F4)

void FUN_06027a4e(void)
{
    u32 zero = 0;
    u32 mask_f000 = 0x0000F000;
    u32 base_25e00000 = 0x25E00000;
    u32 *work_base;
    u32 *table_base;
    u32 *dest_base;
    u32 *src_base;
    u32 *dest_ptr;
    u32 *src_ptr;
    u32 index;
    u32 count;
    u32 temp;
    u32 temp2;
    u32 temp3;
    u32 byte_val;
    u32 word_val;
    u32 offset;
    u32 stride;
    u32 loop_counter;
    u32 table_entry;
    u32 mask_007f0000;

    work_base = (u32 *)(G_060A14E0 + zero);
    count = 4;

    goto check_entry;

copy_loop:
    index = (u32)(s16)zero;
    temp = G_060A16F4;
    index = index << 2;
    table_entry = *(u32 *)((u8 *)temp + index);

    if (table_entry >= 0) {
        goto done;
    }

    stride = 52;
    temp2 = (u32)(s16)zero;
    temp3 = G_060BFBCC;
    word_val = *(u16 *)temp3;
    temp2 = temp2 << 1;
    temp3 = (u32)(s16)((s32)((u16)word_val * (u16)stride) >> 16);
    temp = 76;
    word_val = G_06068B0C;
    temp3 = (u32)(s16)((s32)((u16)temp * (u16)zero) >> 16);
    temp3 = temp3 + word_val;
    offset = temp3 + 6;
    temp2 = temp2 + offset;
    temp3 = G_060A14E0;
    temp = (u32)(s16)((s32)((u16)word_val * (u16)zero) >> 16);
    temp = temp + temp3;
    byte_val = *(u8 *)((u8 *)temp + 2);
    byte_val = byte_val & 0xFF;

    if (byte_val == 1) {
        word_val = *(u16 *)temp2;
        goto alt_path;
    }

    byte_val = *(u8 *)((u8 *)temp + 5);
    byte_val = byte_val & 0xFF;

    if (byte_val == 1) {
        word_val = word_val & 0xFFFF;
        temp2 = word_val;
        temp2 = temp2 << 8;
        temp2 = temp2 & mask_f000;
        temp3 = word_val >> 3;
        temp3 = temp3 & 224;
        word_val = *(u16 *)((u8 *)work_base + 10);
        word_val = word_val | temp3;
        *(u16 *)((u8 *)work_base + 10) = (u16)word_val;
    } else {
        word_val = word_val & 0xFFFF;
        temp2 = word_val;
        temp2 = temp2 << 8;
        temp2 = temp2 & mask_f000;
        temp3 = word_val >> 3;
        temp3 = temp3 & 224;
        word_val = *(u16 *)((u8 *)work_base + 10);
        word_val = word_val | temp3;
        *(u16 *)((u8 *)work_base + 10) = (u16)word_val;
        goto second_phase;
    }

    goto second_phase;

alt_path:
    word_val = word_val & 0xFFFF;
    temp2 = word_val;
    temp2 = temp2 << 2;
    temp2 = temp2 << 2;
    temp2 = temp2 & mask_f000;

second_phase:
    stride = 52;
    temp2 = G_060BFBCC;
    word_val = *(u16 *)temp2;
    temp = G_06068B11;
    temp3 = (u32)(s16)((s32)((u16)word_val * (u16)stride) >> 16);
    word_val = G_0606866C;
    temp3 = (u32)(s16)temp3;
    byte_val = *(u8 *)((u8 *)temp + temp3);
    temp3 = zero;

    if (temp3 > table_entry) {
        table_entry = table_entry + 1;
    } else {
        table_entry = table_entry;
    }

    byte_val = byte_val << 2;
    byte_val = byte_val << 2;
    byte_val = byte_val << 2;
    byte_val = byte_val + word_val;
    byte_val = byte_val + zero;
    dest_ptr = (u32 *)byte_val;
    table_entry = table_entry >> 1;
    dest_base = dest_ptr;

    do {
        word_val = *(u16 *)dest_ptr;
        word_val = word_val | temp2;
        *(u16 *)dest_ptr = (u16)word_val;
        dest_ptr = dest_ptr + 2;
        table_entry = table_entry - 1;
    } while ((s32)table_entry > 0);

    goto done;

check_entry:
    index = (u32)(s16)zero;
    temp = G_060A16F4;
    index = index << 2;
    table_entry = *(u32 *)((u8 *)temp + index);

    if (table_entry < 0) {
        goto copy_loop;
    }

done:
    ;
}
