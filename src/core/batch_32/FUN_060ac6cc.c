/* ROM 0x060AC6CC */
// @func 0x060AC6CC DECOMPILED
#include "sh2.h"

extern void FUN_060ac84c(u32 *dest, u32 *src, u16 count);

#define G_060C34E4 (*(u16 *)0x060C34E4)
#define G_060C34E8 (*(u32 *)0x060C34E8)
#define G_060C34DC (*(u32 *)0x060C34DC)
#define G_060C280C ((u32 *)0x060C280C)
#define G_060C34EC (*(u32 *)0x060C34EC)
#define G_060C34E0 (*(u32 *)0x060C34E0)
#define G_060C2E74 ((u32 *)0x060C2E74)
#define G_060C54DE (*(u16 *)0x060C54DE)
#define G_060C270C ((u32 *)0x060C270C)
#define G_060C3500 (*(u32 *)0x060C3500)
#define G_060C2628 (*(u32 *)0x060C2628)
#define G_060C262C ((u32 *)0x060C262C)
#define G_060C2654 ((u32 *)0x060C2654)

void FUN_060ac6cc(void)
{
    u16 *ptr_a;
    u16 flag;
    u32 *src_ptr;
    u32 *dst_ptr;
    u32 count;
    u32 val;

    ptr_a = (u16 *)0x060C34E4;

    if (G_060C34E4 != 0 && G_060C34E8 != 0) {
        src_ptr = (u32 *)G_060C34DC;
        dst_ptr = (u32 *)G_060C34E8;
        count = *src_ptr << 1;
        FUN_060ac84c(dst_ptr, G_060C280C, (u16)count);
        G_060C34E4 = 0;
    }

    if (G_060C34E4 != 0 && G_060C34EC != 0) {
        src_ptr = (u32 *)G_060C34E0;
        dst_ptr = (u32 *)G_060C34EC;
        count = *src_ptr << 1;
        FUN_060ac84c(dst_ptr, G_060C2E74, (u16)count);
        G_060C34E4 = 0;
    }

    flag = G_060C54DE;

    if (flag == 1) {
        count = 0x8000;
        dst_ptr = (u32 *)G_060C3500;
        FUN_060ac84c(dst_ptr, G_060C270C, (u16)count);
    } else if (flag == 2) {
        count = 1;
        dst_ptr = (u32 *)G_060C3500;
        FUN_060ac84c(dst_ptr, G_060C270C, (u16)count);
    }

    dst_ptr = (u32 *)G_060C2628;
    count = 40;
    FUN_060ac84c(dst_ptr, G_060C262C, (u16)count);

    count = 72;
    dst_ptr = (u32 *)G_060C2628;
    FUN_060ac84c(dst_ptr, G_060C2654, (u16)count);
}
