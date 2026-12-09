/* ROM 0x060AE4CC */
// @func 0x060AE4CC DECOMPILED
#include "sh2.h"

#define G_060AE592 (*(u16 *)0x060AE592)
#define G_060AE594 (*(u16 *)0x060AE594)
#define G_060AE598 (*(u32 *)0x060AE598)
#define G_060AE59C (*(u32 *)0x060AE59C)
#define G_060AE5A0 (*(u32 *)0x060AE5A0)
#define G_060AE5A4 (*(u32 *)0x060AE5A4)

extern void FUN_060563cc(u32 channel, u32 port, u32 value);

void FUN_060ae4cc(void)
{
    u32 one = 1;
    u32 green_mask = G_060AE598;
    u32 port_base = G_060AE59C;
    u32 data_ptr = G_060AE5A0;
    u32 func_addr = G_060AE5A4;
    u16 port_sel = G_060AE592;
    u16 blue_mask = G_060AE594;
    u16 val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)data_ptr;
    val = (val & green_mask);
    *(u16 *)data_ptr = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)data_ptr;
    val = (val & blue_mask);
    *(u16 *)data_ptr = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 2);
    val = (val & green_mask);
    *(u16 *)(data_ptr + 2) = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 2);
    val = (val & blue_mask);
    *(u16 *)(data_ptr + 2) = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 4);
    val = (val & green_mask);
    *(u16 *)(data_ptr + 4) = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 4);
    val = (val & blue_mask);
    *(u16 *)(data_ptr + 4) = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 6);
    val = (val & green_mask);
    *(u16 *)(data_ptr + 6) = val;

    FUN_060563cc(one, port_sel, port_base);
    val = *(u16 *)(data_ptr + 4);
    val = (val & blue_mask);
    *(u16 *)(data_ptr + 4) = val;

    FUN_060563cc(one, port_sel, port_base);
}
