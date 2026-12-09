/* ROM 0x0602E4B8 */
// @func 0x0602E4B8 DECOMPILED
#include "sh2.h"

extern void FUN_06055f78(void);

#define G_0606C3E4 (*(u16 *)0x0606C3E4)
#define G_0606C384 (*(u16 *)0x0606C384)

void FUN_0602e4b8(u16 arg_r4, u16 arg_r5)
{
    u16 *work_base = (u16 *)0x0606C3E4;
    u16 boundary_val = *(u16 *)0x0602E50A;
    u16 second_boundary = *(u16 *)0x0602E50C;
    u16 third_boundary = *(u16 *)0x0602E50E;
    u16 packed_val;
    u16 half_width;
    u16 half_height;
    u16 adjusted_x;
    u16 adjusted_y;

    packed_val = (boundary_val - arg_r4) >> 1;
    half_width = (second_boundary - arg_r5) >> 1;
    adjusted_x = arg_r4 + packed_val - 1;
    adjusted_y = arg_r5 + half_width - 1;

    work_base[5] = (arg_r4 << 8) | arg_r5;
    work_base[6] = packed_val;
    work_base[7] = half_width;
    work_base[8] = adjusted_x;
    work_base[9] = half_width;
    work_base[10] = adjusted_x;
    work_base[11] = adjusted_y;
    work_base[12] = packed_val;
    work_base[13] = third_boundary;

    FUN_06055f78();
}
