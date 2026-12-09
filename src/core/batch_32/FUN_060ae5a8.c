/* ROM 0x060AE5A8 */
// @func 0x060AE5A8 DECOMPILED
#include "sh2.h"

extern void FUN_060563cc(u32 channel, u32 param1, u32 param2);

#define G_060AE650 (*(u16 *)0x060AE650)
#define G_060AE652 (*(u16 *)0x060AE652)
#define G_060AE654 (*(u32 *)0x060AE654)
#define G_060AE658 (*(u32 *)0x060AE658)
#define G_060AE65C (*(u32 *)0x060AE65C)
#define G_060AE660 (*(u32 *)0x060AE660)

void FUN_060ae5a8(void)
{
    u32 channel = 1;
    u32 mask_green = G_060AE654;
    u32 base_addr = G_060AE658;
    u16 *reg_ptr = (u16 *)G_060AE65C;
    u16 param1;
    u16 mask_other;
    u16 val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = *reg_ptr;
    val &= mask_green;
    *reg_ptr = val;

    mask_other = G_060AE652;
    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = *reg_ptr;
    val &= mask_other;
    *reg_ptr = val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = reg_ptr[1];
    val &= mask_green;
    reg_ptr[1] = val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = reg_ptr[1];
    val &= mask_other;
    reg_ptr[1] = val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    reg_ptr[2] = 0;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = reg_ptr[3];
    val &= mask_green;
    reg_ptr[3] = val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);

    val = reg_ptr[3];
    val &= mask_other;
    reg_ptr[3] = val;

    param1 = G_060AE650;
    FUN_060563cc(channel, param1, base_addr);
}
