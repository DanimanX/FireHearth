/* ROM 0x060B5F5C */
// @func 0x060B5F5C DECOMPILED
#include "sh2.h"

typedef struct {
    u32 bit31 : 1;
    u32 pad   : 31;
} CoffFlags;

typedef struct {
    u8 pad0[32];
    u16 f20;
} Reg060C262C;

typedef struct {
    u16 pad0[2];
    u16 f4;
    u16 f6;
} Ctrl060C3528;

#define G_060C3568 ((volatile CoffFlags *)0x060C3568)
#define G_060C262C ((volatile Reg060C262C *)0x060C262C)
#define G_060C3528 ((volatile Ctrl060C3528 *)0x060C3528)
#define G_060C356C (*(volatile u32 *)0x060C356C)

void FUN_060b5f5c(u32 flags, u32 value, u8 commit_flag)
{
    volatile CoffFlags *coff = G_060C3568;
    volatile Reg060C262C *reg_base = G_060C262C;
    volatile Ctrl060C3528 *ctrl_struct = G_060C3528;

    if (flags & 0x0100) {
        coff->bit31 = 1;
        ctrl_struct->f6 = (u16)((ctrl_struct->f6 & 0xFF0F) | (value << 4));
    }

    if ((flags & 4) || (flags & 2)) {
        coff->bit31 = 1;
        ctrl_struct->f4 = (u16)((ctrl_struct->f4 & 0xFFF0) | value);
        if (commit_flag) {
            reg_base->f20 |= 0x0100;
        } else {
            reg_base->f20 &= 0xFEFF;
        }
    }

    if ((flags & 8) || (flags & 0x0080)) {
        coff->bit31 = 1;
        ctrl_struct->f4 = (u16)((ctrl_struct->f4 & 0xFF0F) | (value << 4));
        if (commit_flag) {
            reg_base->f20 |= 0x0200;
        } else {
            reg_base->f20 &= 0xFDFF;
        }
    }

    if (flags & 0x10) {
        coff->bit31 = 1;
        ctrl_struct->f4 = (u16)((ctrl_struct->f4 & 0xF0FF) | (value << 8));
        if (commit_flag) {
            reg_base->f20 |= 0x0400;
        } else {
            reg_base->f20 &= 0xFBFF;
        }
    }

    if (flags & 0x20) {
        coff->bit31 = 1;
        ctrl_struct->f4 = (u16)((ctrl_struct->f4 & 0x0FFF) | (value << 12));
        if (commit_flag) {
            reg_base->f20 |= 0x0800;
        } else {
            reg_base->f20 &= 0xF7FF;
        }
    }

    if (flags & 1) {
        coff->bit31 = 1;
        ctrl_struct->f6 = (u16)((ctrl_struct->f6 & 0xFFF0) | value);
        if (commit_flag) {
            reg_base->f20 |= 0x1000;
        } else {
            reg_base->f20 &= 0xEFFF;
        }
    }

    if (flags & 0x00040000) {
        G_060C356C = value;
    }
}
