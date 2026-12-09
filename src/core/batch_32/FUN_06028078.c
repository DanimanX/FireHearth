/* ROM 0x06028078 */
// @func 0x06028078 DECOMPILED
#include "sh2.h"

#define G_0609CCB4 (*(u32 *)0x0609CCB4)

/* Maps a mode index to a color key and pixel format, storing results in the high work RAM struct. */
void FUN_06028078(s16 mode_index)
{
    u32 color_key;
    u32 *work_ram;
    u32 pixel_format;
    u32 palette_base;
    u32 value;

    color_key = 0xFFFF0000u;
    pixel_format = 0x00010000u;
    work_ram = (u32 *)0x0609CCB4;

    if (mode_index == 0) {
        value = 1;
        work_ram[2] = value;
        work_ram[0] = 0;
    } else if (mode_index == 1) {
        value = 0;
        work_ram[2] = value;
        work_ram[0] = value;
    } else if (mode_index == 2) {
        value = 3;
        work_ram[2] = value;
        work_ram[0] = color_key;
    } else if (mode_index == 3) {
        value = 2;
        work_ram[2] = value;
        work_ram[0] = pixel_format;
    } else if (mode_index == 4) {
        value = 7;
        work_ram[2] = value;
        work_ram[0] = pixel_format;
    } else if (mode_index == 5) {
        value = 6;
        work_ram[2] = value;
        work_ram[0] = pixel_format;
    } else if (mode_index == 6) {
        value = 5;
        work_ram[2] = value;
        work_ram[0] = color_key;
    } else if (mode_index == 7) {
        goto case_7;
    } else if (mode_index == 8) {
        goto case_8;
    } else {
        goto done;
    }

case_7:
    value = 4;
    work_ram[2] = value;
    work_ram[0] = color_key;
    goto done;

case_8:
    value = 8;
    work_ram[2] = value;
    work_ram[0] = color_key;

done:
    ;
}
