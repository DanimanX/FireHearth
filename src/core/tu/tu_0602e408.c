/* Translation unit tu_0602e408 (0x0602E408..0x0603049C) */
#include "sh2.h"

extern void FUN_060acce8(u32 a, u32 b);
extern void FUN_060aca88(u32 a, u32 b, u32 c);
extern void sys_push_vblank_handlers(u32 a, u32 b);
extern void FUN_0600addc(u32 a);
extern void FUN_060af224(u32 *p);
extern void FUN_060af3b2(u32 a, u32 b, u32 c, s16 d, s16 e);
extern void FUN_060aea80(u32 a);
extern void FUN_060aeb48(void);
extern void sys_pop_vblank_handlers(void);
extern void FUN_0600ae10(void);
extern void FUN_06055f78(void *dst, const void *src, u16 len);

/* @func 0x0602E408 DECOMPILED */
void FUN_0602e408(void)
{
    u32 local;

    FUN_060acce8(0x0000FF00, 7);
    FUN_060acce8(60, 0);
    FUN_060aca88(1, 1, 1);
    *(u8 *)0x060C3568 |= 4;
    *(u16 *)0x060C3556 &= 0xFFBF;
    sys_push_vblank_handlers(0x0602E4A2, 0);
    FUN_0600addc(0x0602E4B0);
    FUN_060af224(&local);
    FUN_060af3b2(0x00008000, 0, 0, 319, 223);
    FUN_060aea80(1);
    FUN_060aeb48();
    FUN_060aeb48();
    FUN_060aea80(0x0000FFFF);
}

/* @func 0x0602E482 DECOMPILED */
void FUN_0602e482(void)
{
    *(u8 *)0x060C3568 |= 4;
    *(u16 *)0x060C3556 = (*(u16 *)0x060C3556 & 0xFFBF) | 0x40;
    sys_pop_vblank_handlers();
    FUN_0600ae10();
}

/* @func 0x0602E4B8 DECOMPILED */
void FUN_0602e4b8(u32 arg_r4, u32 arg_r5)
{
    u16 *work_base = (u16 *)0x0606C3E4;
    u32 packed_val;
    u32 half_width;

    work_base[5] = (u16)(((arg_r4 >> 3) << 8) | arg_r5);
    packed_val = (320u - arg_r4) >> 1;
    half_width = (224u - arg_r5) >> 1;
    arg_r4 = arg_r4 + packed_val - 1;
    arg_r5 = arg_r5 + half_width - 1;

    work_base[6] = (u16)packed_val;
    work_base[7] = (u16)half_width;
    work_base[8] = (u16)arg_r4;
    work_base[9] = (u16)half_width;
    work_base[10] = (u16)arg_r4;
    work_base[11] = (u16)arg_r5;
    work_base[12] = (u16)packed_val;
    work_base[13] = (u16)arg_r5;

    FUN_06055f78((void *)0x25C00000, (const void *)0x0606C384, 160);
}
