/* ROM 0x0603A2D4 */
// @func 0x0603A2D4 DECOMPILED
#include "sh2.h"

extern void FUN_06007ba2(void);

void FUN_0603a2d4(u16 *input_samples)
{
    u16 *sample_ptr;
    u16 *copy_ptr;
    u16 *output_ptr;
    s32 sample_count;
    s32 sample_value;
    s32 bits_1_to_7;
    s32 bits_8_to_15;
    s32 sign_bit;
    s32 packed_word;

    FUN_06007ba2();

    sample_ptr = input_samples;
    copy_ptr = (u16 *)0x060A4D66;
    output_ptr = (u16 *)0x060A5566;
    sample_count = 4;

    /* Process sample 0 */
    sample_value = *sample_ptr;
    *copy_ptr = (u16)sample_value;
    bits_1_to_7 = (sample_value >> 1) & 15;
    bits_8_to_15 = (sample_value >> 8) & 15;
    if (sample_value >= 0) {
        sign_bit = 0;
    } else {
        sign_bit = 0x8000;
    }
    packed_word = sign_bit | (bits_8_to_15 << 5) | bits_1_to_7;
    *output_ptr = (u16)packed_word;

    sample_ptr += 2;
    copy_ptr += 2;
    output_ptr += 2;
    sample_count--;

    /* Process sample 1 */
    sample_value = *sample_ptr;
    *copy_ptr = (u16)sample_value;
    bits_1_to_7 = (sample_value >> 1) & 15;
    bits_8_to_15 = (sample_value >> 8) & 15;
    if (sample_value >= 0) {
        sign_bit = 0;
    } else {
        sign_bit = 0x8000;
    }
    packed_word = sign_bit | (bits_8_to_15 << 5) | bits_1_to_7;
    *output_ptr = (u16)packed_word;

    sample_ptr += 2;
    copy_ptr += 2;
    output_ptr += 2;
    sample_count--;

    /* Process sample 2 */
    sample_value = *sample_ptr;
    *copy_ptr = (u16)sample_value;
    bits_1_to_7 = (sample_value >> 1) & 15;
    bits_8_to_15 = (sample_value >> 8) & 15;
    if (sample_value >= 0) {
        sign_bit = 0;
    } else {
        sign_bit = 0x8000;
    }
    packed_word = sign_bit | (bits_8_to_15 << 5) | bits_1_to_7;
    *output_ptr = (u16)packed_word;

    sample_ptr += 2;
    copy_ptr += 2;
    output_ptr += 2;
    sample_count--;

    /* Process sample 3 */
    sample_value = *sample_ptr;
    *copy_ptr = (u16)sample_value;
    bits_1_to_7 = (sample_value >> 1) & 15;
    bits_8_to_15 = (sample_value >> 8) & 15;
    if (sample_value >= 0) {
        sign_bit = 0;
    } else {
        sign_bit = 0x8000;
    }
    packed_word = sign_bit | (bits_8_to_15 << 5) | bits_1_to_7;
    *output_ptr = (u16)packed_word;
}
