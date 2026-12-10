/* ROM 0x060BE562 */
// @func 0x060BE562 DECOMPILED
#include "sh2.h"

#define G_060BE5B8 (*(u32 *)0x060BE5B8)
#define G_060BE5BC (*(u32 *)0x060BE5BC)
#define G_060BE5C0 (*(u32 *)0x060BE5C0)
#define G_060BE5C4 (*(u32 *)0x060BE5C4)
#define G_060BE5C8 (*(u32 *)0x060BE5CC)

extern u32 FUN_06055958(u32 param_1, u32 param_2);

void FUN_060be562(u8 *src, u32 *dst)
{
    u32 packed_header;
    u32 high_word;
    u32 low_word;
    u32 masked_value;
    u32 table_base;
    u32 alloc_result;
    u32 loop_counter;
    u32 pixel_byte;
    u32 shift_amount;
    u32 doubled_shift;
    u32 half_shift;
    u32 index_a;
    u32 index_b;
    u32 index_c;
    u32 index_d;
    u32 color_value;
    u32 temp_a;
    u32 temp_b;
    u32 end_offset;
    u32 packed_rgba;
    u32 pixel_count;
    u32 zero_const;

    table_base = G_060BE5BC;

    high_word = (u32)(*(u16 *)src);
    low_word = (u32)(*(u16 *)(src + 2));

    high_word = high_word << 16;
    high_word = high_word & G_060BE5C0;
    low_word = low_word & G_060BE5C4;
    packed_header = high_word | low_word;
    packed_header = packed_header & G_060BE5C8;

    alloc_result = FUN_06055958(packed_header - 4, 6);

    if (alloc_result < 0) {
        return;
    }

    pixel_byte = (u32)(*src);
    pixel_byte = pixel_byte & 0xFF;

    if (pixel_byte == 32) {
        goto func_exit;
    }

    loop_counter = alloc_result;

    if (loop_counter == 0) {
        goto func_exit;
    }

    /* 4-pixel-per-entry loop */
    do {
        shift_amount = (u32)(*(u8 *)(src + 5));
        shift_amount = shift_amount << 1;
        doubled_shift = (u32)(*(u8 *)(src + 4));
        half_shift = doubled_shift;
        doubled_shift = doubled_shift + shift_amount;
        half_shift = half_shift + half_shift;
        half_shift = half_shift >> 1;

        /* pixel 0 */
        pixel_byte = (u32)(*src);
        src += 1;
        pixel_byte = pixel_byte & 0xFF;

        index_a = doubled_shift + pixel_byte;
        index_a = index_a << 2;
        color_value = *(u32 *)(table_base + index_a);
        color_value = color_value << 16;

        index_b = pixel_byte - half_shift;
        index_b = index_b << 2;
        temp_a = *(u32 *)(table_base + index_b);
        temp_a = temp_a << 8;
        color_value = color_value | temp_a;

        index_c = shift_amount + pixel_byte;
        index_c = index_c << 2;
        temp_b = *(u32 *)(table_base + index_c);
        color_value = color_value | temp_b;

        color_value = color_value | G_060BE5B8;
        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 1 */
        pixel_byte = (u32)(*src);
        src += 1;
        pixel_byte = pixel_byte & 0xFF;

        index_a = doubled_shift + pixel_byte;
        index_a = index_a << 2;
        color_value = *(u32 *)(table_base + index_a);
        color_value = color_value << 16;

        index_b = pixel_byte - half_shift;
        index_b = index_b << 2;
        temp_a = *(u32 *)(table_base + index_b);
        temp_a = temp_a << 8;
        color_value = color_value | temp_a;

        index_c = shift_amount + pixel_byte;
        index_c = index_c << 2;
        temp_b = *(u32 *)(table_base + index_c);
        color_value = color_value | temp_b;

        color_value = color_value | G_060BE5B8;
        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 2 */
        pixel_byte = (u32)(*src);
        src += 1;
        pixel_byte = pixel_byte & 0xFF;

        index_a = doubled_shift + pixel_byte;
        index_a = index_a << 2;
        color_value = *(u32 *)(table_base + index_a);
        color_value = color_value << 16;

        index_b = pixel_byte - half_shift;
        index_b = index_b << 2;
        temp_a = *(u32 *)(table_base + index_b);
        temp_a = temp_a << 8;
        color_value = color_value | temp_a;

        index_c = shift_amount + pixel_byte;
        index_c = index_c << 2;
        temp_b = *(u32 *)(table_base + index_c);
        color_value = color_value | temp_b;

        color_value = color_value | G_060BE5B8;
        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 3 */
        pixel_byte = (u32)(*src);
        pixel_byte = pixel_byte & 0xFF;

        index_a = doubled_shift + pixel_byte;
        index_a = index_a << 2;
        color_value = *(u32 *)(table_base + index_a);
        color_value = color_value << 16;

        index_b = pixel_byte - half_shift;
        index_b = index_b << 2;
        temp_a = *(u32 *)(table_base + index_b);
        temp_a = temp_a << 8;
        color_value = color_value | temp_a;

        index_c = shift_amount + pixel_byte;
        index_c = index_c << 2;
        temp_b = *(u32 *)(table_base + index_c);
        color_value = color_value | temp_b;

        color_value = color_value | G_060BE5B8;
        *(u32 *)dst = color_value;

        loop_counter = loop_counter - 1;
        dst += 4;
        src += 3;

    } while (loop_counter > 0);

func_exit:
    return;
}
