/* ROM 0x060AEEB0 */
// @func 0x060AEEB0 DECOMPILED
#include "sh2.h"

extern s32 FUN_060563cc(s32, s32, s32);

#define G_060AEEF2 (*(u16 *)0x060AEEF2)
#define G_060AEEF4 (*(u32 *)0x060AEEF4)
#define G_060AEEF8 (*(u32 *)0x060AEEF8)
#define G_060AEEFC (*(u32 *)0x060AEEFC)
#define G_060AF028 (*(u16 *)0x060AF028)
#define G_060AF02A (*(u16 *)0x060AF02A)
#define G_060AF02C (*(u32 *)0x060AF02C)
#define G_060AF030 (*(u32 *)0x060AF030)
#define G_060AF034 (*(u32 *)0x060AF034)
#define G_060AF038 (*(u32 *)0x060AF038)
#define G_060AF03C (*(u32 *)0x060AF03C)
#define G_060AF0BC (*(u16 *)0x060AF0BC)
#define G_060AF0C0 (*(u32 *)0x060AF0C0)
#define G_060AF0C4 (*(u32 *)0x060AF0C4)
#define G_060AF0C8 (*(u32 *)0x060AF0C8)

void FUN_060aeeb0(s32 channel, s32 flags, s32 val6, s32 val7, s32 val8)
{
    u32 *timer_base;
    u32 *timer_base2;
    s32 timer_id;
    u16 timer_reg;
    u32 mask;
    u16 *reg_ptr;
    u16 val;

    timer_base = (u32 *)G_060AEEF4;
    timer_base2 = (u32 *)G_060AEEF8;

    if (channel < 0) {
        timer_id = 1;
        timer_reg = G_060AEEF2;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        *reg_ptr = (u16)val6;

        timer_id = 1;
        timer_reg = G_060AEEF2;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        reg_ptr += 1;
        *reg_ptr = (u16)val7;

        timer_id = 1;
        timer_reg = G_060AEEF2;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 2);
        *reg_ptr = (u16)val8;
    } else {
        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 2);
        *reg_ptr = (u16)val6;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 3);
        *reg_ptr = (u16)val7;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 4);
        *reg_ptr = (u16)val8;
    }

    mask = G_060AF02A & flags;
    if (mask & 1) {
        mask = G_060AF030;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 64;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | (channel << 6);
        *reg_ptr = val;
    }

    mask = 4 & flags;
    if (mask) {
        mask = G_060AF034;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 1;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | channel;
        *reg_ptr = val;
    }

    mask = 8 & flags;
    if (mask) {
        mask = G_060AF038;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 2;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | (channel << 1);
        *reg_ptr = val;
    }

    mask = 16 & flags;
    if (mask) {
        mask = G_060AF03C;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 4;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF028;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | (channel << 2);
        *reg_ptr = val;
    }

    mask = 32 & flags;
    if (mask) {
        mask = G_060AF0C0;

        timer_id = 1;
        timer_reg = G_060AF0BC;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 8;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF0BC;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | (channel << 3);
        *reg_ptr = val;
    }

    mask = 1 & flags;
    if (mask) {
        mask = G_060AF0C8;

        timer_id = 1;
        timer_reg = G_060AF0BC;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        val = *(u16 *)timer_base2;
        val = (val & mask) | 16;
        *(u16 *)timer_base2 = val;

        timer_id = 1;
        timer_reg = G_060AF0BC;
        FUN_060563cc(timer_id, timer_reg, (s32)timer_base);
        reg_ptr = (u16 *)(timer_base2 + 1);
        val = *reg_ptr;
        val = (val & mask) | (channel << 4);
        *reg_ptr = val;
    }
}
