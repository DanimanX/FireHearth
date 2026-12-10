/* ROM 0x06040644 */
// @func 0x06040644 DECOMPILED
#include "sh2.h"

#define G_0607A87D (*(u8 *)0x0607A87D)
#define G_0607853C (*(u8 *)0x0607853C)

extern void FUN_06055958(u32 a, u32 b, u32 c, u32 d, u32 e);

/* Processes a string buffer character by character, performing
   word-wrap line breaking with a column width check. */
void FUN_06040644(u32 *param_struct, u8 *char_buffer)
{
    u32 char_index;
    u32 accumulated_width;
    u32 line_width;
    u32 line_height;
    u32 current_char;
    u32 space_width;
    u32 tab_stop;
    u8 *glyph_table;
    u8 *width_table;
    u32 result;

    char_index = 0;
    glyph_table = &G_0607A87D;
    width_table = &G_0607853C;

    accumulated_width = 0;
    line_width = (u32)(s16)param_struct[5];
    line_height = (u32)(s16)param_struct[6];
    current_char = G_0607A87D;
    space_width = 32;
    tab_stop = (u32)(s16)param_struct[8];

    FUN_06055958(3, (u32)width_table, (u32)width_table, 0, 0);

    goto loop_entry;

    for (;;) {
        if ((s8)current_char == 125) {
            result = (u32)-1;
            goto epilogue;
        }
        if ((s8)current_char == 32) {
            goto handle_space;
        }

        {
            u32 row_offset;
            u32 glyph_width;
            u32 new_width;
            u32 height_check;

            row_offset = (u32)(s16)(s8)(current_char - 32) * 95;
            glyph_width = (u32)(s16)(width_table[row_offset + (u32)(s8)current_char]);
            accumulated_width = accumulated_width - glyph_width;
            new_width = (u32)(s16)param_struct[1] + accumulated_width;
            height_check = (u32)(s16)param_struct[2] + line_height;
            height_check = height_check + 1;

            if ((s32)new_width <= (s32)height_check) {
                result = 0;
                goto epilogue;
            }

            accumulated_width = accumulated_width + tab_stop;
            current_char = (s8)current_char - 32;
            goto advance;
        }

handle_space:
        {
            u32 new_width;
            u32 height_check;
            u32 saved_char;
            u8 space_glyph;

            new_width = (u32)(s16)param_struct[1] + accumulated_width;
            height_check = (u32)(s16)param_struct[2] + line_height;
            height_check = height_check + 1;

            if ((s32)new_width <= (s32)height_check) {
                result = char_index;
                goto epilogue;
            }

            current_char = char_index;
            saved_char = *(u8 *)(param_struct + 1);
            space_glyph = *(u8 *)(param_struct + 1 + accumulated_width);
            char_index = char_index + 1;
            accumulated_width = accumulated_width - (u32)space_glyph;
            accumulated_width = accumulated_width + saved_char;
            goto advance;
        }

advance:
        char_index = char_index + 1;

loop_entry:
        current_char = char_buffer[char_index];
        if ((s8)current_char == 0) {
            break;
        }
    }

    result = 0;

epilogue:
    (void)result;
}
