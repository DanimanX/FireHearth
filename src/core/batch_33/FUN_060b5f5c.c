/* ROM 0x060B5F5C */
// @func 0x060B5F5C DECOMPILED
#include "sh2.h"

#define G_060B6022 (*(u16 *)0x060B6022)
#define G_060B6024 (*(u16 *)0x060B6024)
#define G_060B6026 (*(u16 *)0x060B6026)
#define G_060B6028 (*(u32 *)0x060B6028)
#define G_060B602C (*(u32 *)0x060B602C)
#define G_060B6030 (*(u32 *)0x060B6030)
#define G_060B6034 (*(u32 *)0x060B6034)
#define G_060B6038 (*(u32 *)0x060B6038)
#define G_060B603C (*(u32 *)0x060B603C)
#define G_060B6040 (*(u32 *)0x060B6040)
#define G_060B6110 (*(u16 *)0x060B6110)
#define G_060B6112 (*(u16 *)0x060B6112)
#define G_060B6114 (*(u16 *)0x060B6114)
#define G_060B6116 (*(u16 *)0x060B6116)
#define G_060B6118 (*(u32 *)0x060B6118)
#define G_060B611C (*(u32 *)0x060B611C)
#define G_060B6120 (*(u32 *)0x060B6120)
#define G_060B6124 (*(u32 *)0x060B6124)
#define G_060B6128 (*(u32 *)0x060B6128)
#define G_060B612C (*(u32 *)0x060B612C)

extern void FUN_060563cc(u32 channel, u32 arg1, u32 arg2);

void FUN_060b5f5c(u32 flags, u32 value, u32 commit_flag)
{
    u32 *work_base = (u32 *)G_060B6028;
    u32 *reg_base = (u32 *)G_060B602C;
    u16 *ctrl_struct = (u16 *)G_060B6030;
    u32 one = 1;
    u32 mask;
    u32 val;
    u32 commit;

    mask = flags & G_060B6022;
    if (mask & 1) {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[3];
        val = (val & 0xFF0F) | ((value << 4) & 0xFF0F);
        ctrl_struct[3] = (u16)val;
    }

    mask = flags & 4;
    if (!(mask)) {
        mask = flags & 2;
        if (mask) goto skip_bit1;
    }
    {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[2];
        commit = (u8)commit_flag;
        val = (val & 0xFFF0) | value;
        ctrl_struct[2] = (u16)val;
        if (commit) {
            reg_base[16] = (u16)(reg_base[16] | G_060B6022);
        } else {
            reg_base[16] = (u16)(reg_base[16] & 0xFEFF);
        }
    }
skip_bit1:

    mask = flags & 8;
    if (!(mask)) {
        mask = flags & G_060B6024;
        if (mask) goto skip_bit3;
    }
    {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[2];
        commit = (u8)commit_flag;
        val = (val & 0xFF0F) | ((value << 4) & 0xFF0F);
        ctrl_struct[2] = (u16)val;
        if (commit) {
            reg_base[16] = (u16)(reg_base[16] | G_060B6026);
        } else {
            reg_base[16] = (u16)(reg_base[16] & 0xFDFF);
        }
    }
skip_bit3:

    mask = flags & 0x10;
    if (mask) {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[2];
        commit = (u8)commit_flag;
        val = (val & 0xF0FF) | ((value << 8) & 0xF0FF);
        ctrl_struct[2] = (u16)val;
        if (commit) {
            reg_base[16] = (u16)(reg_base[16] | G_060B6110);
        } else {
            reg_base[16] = (u16)(reg_base[16] & 0xFBFF);
        }
    }

    mask = flags & 0x20;
    if (mask) {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[2];
        commit = (u8)commit_flag;
        val = (val & G_060B6112) | ((value << 10) & G_060B6112);
        ctrl_struct[2] = (u16)val;
        if (commit) {
            reg_base[16] = (u16)(reg_base[16] | G_060B6114);
        } else {
            reg_base[16] = (u16)(reg_base[16] & 0xF7FF);
        }
    }

    mask = flags & one;
    if (mask) {
        FUN_060563cc(one, 1, (u32)work_base);
        val = ctrl_struct[3];
        commit = (u8)commit_flag;
        val = (val & 0xFFF0) | value;
        ctrl_struct[3] = (u16)val;
        if (commit) {
            reg_base[16] = (u16)(reg_base[16] | G_060B6116);
        } else {
            reg_base[16] = (u16)(reg_base[16] & 0xEFFF);
        }
    }
}
