/* ROM 0x060421E8 */
// @func 0x060421E8 DECOMPILED
#include "sh2.h"

extern u16 FUN_060af756(u16 *ptr);
extern void FUN_060afa2c(u32 value);

#define G_0604231C (*(u16 *)0x0604231C)
#define G_06042320 (*(u32 *)0x06042320)
#define G_060AF756 ((u16 *)0x060AF756)
#define G_060AFA2C ((u32)0x060AFA2C)
#define G_0604232C (*(u32 *)0x0604232C)

void FUN_060421e8(u32 *out_struct, u32 arg_r5, u32 arg_r6)
{
    u32 *work_ram_ptr;
    u32 param_a;
    u32 param_b;
    u32 index;
    u32 i;
    u32 count;
    u32 product;
    u32 loop_val;

    param_a = arg_r6 & 0xFF;
    param_b = arg_r5 & 0xFF;

    index = (param_a << 2) << 1;

    work_ram_ptr = (u32 *)G_06042320;

    FUN_060af756((u16 *)work_ram_ptr);

    G_0604231C = *(u16 *)work_ram_ptr;

    i = *(u16 *)work_ram_ptr;
    i = i + 1;
    *(u16 *)work_ram_ptr = (u16)i;

    FUN_060afa2c(i - 1);

    count = G_0604232C;
    product = param_b;
    product = (u16)((u32)product * (u32)(param_a & 0xFF));
    product = (product << 2) << 1;

    loop_val = product;
    if (loop_val != 0) {
        do {
            loop_val = loop_val - 1;
            *work_ram_ptr = 0;
            work_ram_ptr = work_ram_ptr + 1;
        } while (loop_val != 0);
    }

    out_struct[0] = count + ((param_b << 2) << 1);

    *(u8 *)(out_struct + 1) = (u8)(param_b & 0xFF);
    *(u8 *)(out_struct + 1) = (u8)((param_b & 0xFF00) >> 8);
    *(u8 *)(out_struct + 1) = (u8)((param_b & 0xFF0000) >> 16);
    *(u8 *)(out_struct + 1) = (u8)((param_b >> 24) & 0xFF);
    *(u8 *)(out_struct + 2) = 1;
}
