/* Translation unit tu_0602e408 (0x0602E408..0x0603049C) */
#include "sh2.h"

extern void FUN_060acce8(void);
extern void FUN_060aca88(void);
extern void sys_push_vblank_handlers(void);
extern void FUN_0600addc(void);
extern void FUN_060af224(void);
extern void FUN_060af3b2(void);
extern void FUN_060aea80(void);
extern void FUN_060aeb48(void);
extern void sys_pop_vblank_handlers(void);
extern void FUN_0600ae10(void);
extern void FUN_060b400e(void);
extern void FUN_06004a20(void);
extern void FUN_06055f78(void);

#define CALL_060ACCE8(a, b) ((void (*)(u32, u32))(void *)FUN_060acce8)(a, b)
#define CALL_060ACA88(a, b, c) ((void (*)(u32, u32, u32))(void *)FUN_060aca88)(a, b, c)
#define CALL_06004708(a, b) ((void (*)(u32, u32))(void *)sys_push_vblank_handlers)(a, b)
#define CALL_0600ADDC(a) ((void (*)(u32))(void *)FUN_0600addc)(a)
#define CALL_060AF224(p) ((void (*)(u32 *))(void *)FUN_060af224)(p)
#define CALL_060AF3B2(a, b, c, d, e) ((void (*)(u32, u32, u32, s16, s16))(void *)FUN_060af3b2)(a, b, c, d, e)
#define CALL_060AEA80(a) ((void (*)(u32))(void *)FUN_060aea80)(a)
#define CALL_060AEB48() ((void (*)(void))(void *)FUN_060aeb48)()
#define CALL_060048B0() ((void (*)(void))(void *)sys_pop_vblank_handlers)()
#define CALL_0600AE10() ((void (*)(void))(void *)FUN_0600ae10)()
#define CALL_060B400E() ((void (*)(void))(void *)FUN_060b400e)()
#define CALL_06004A20() ((void (*)(void))(void *)FUN_06004a20)()
#define CALL_06055F78(dst, src, len) ((void (*)(void *, const void *, u16))(void *)FUN_06055f78)(dst, src, len)

static void FUN_0602e4a2(void);
static void FUN_0602e4b0(void);

/* @func 0x0602E408 DECOMPILED */
void FUN_0602e408(void)
{
    u32 local;

    CALL_060ACCE8(0x0000FF00, 7);
    CALL_060ACCE8(60, 0);
    CALL_060ACA88(1, 1, 1);
    *(u8 *)0x060C3568 |= 4;
    *(u16 *)0x060C3556 &= 0xFFBF;
    CALL_06004708((u32)FUN_0602e4a2, 0);
    CALL_0600ADDC((u32)FUN_0602e4b0);
    CALL_060AF224(&local);
    CALL_060AF3B2(0x00008000, 0, 0, 319, 223);
    CALL_060AEA80(1);
    CALL_060AEB48();
    CALL_060AEB48();
    CALL_060AEA80(0x0000FFFF);
}

/* @func 0x0602E482 DECOMPILED */
void FUN_0602e482(void)
{
    *(u8 *)0x060C3568 |= 4;
    *(u16 *)0x060C3556 = (*(u16 *)0x060C3556 & 0xFFBF) | 0x40;
    CALL_060048B0();
    CALL_0600AE10();
}

static void FUN_0602e4a2(void)
{
    CALL_060B400E();
    CALL_06004A20();
}

static void FUN_0602e4b0(void)
{
    *(u32 *)0x060A1354 = 1;
}

typedef struct {
    u16 f0[5];
    u16 size;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u16 x2;
    u16 y2;
    u16 x3;
    u16 y3;
} Vdp1Cmd;

/* @func 0x0602E4B8 DECOMPILED */
void FUN_0602e4b8(u32 arg_r4, u32 arg_r5)
{
    Vdp1Cmd *work_base = (Vdp1Cmd *)0x0606C3E4;
    u32 packed_val;
    u32 half_width;

    work_base->size = (u16)(((arg_r4 >> 3) << 8) | arg_r5);
    packed_val = (320u - arg_r4) >> 1;
    half_width = (224u - arg_r5) >> 1;
    arg_r4 = arg_r4 + packed_val - 1;
    arg_r5 = arg_r5 + half_width - 1;

    work_base->x0 = (u16)packed_val;
    work_base->y0 = (u16)half_width;
    work_base->x1 = (u16)arg_r4;
    work_base->y1 = (u16)half_width;
    work_base->x2 = (u16)arg_r4;
    work_base->y2 = (u16)arg_r5;
    work_base->x3 = (u16)packed_val;
    work_base->y3 = (u16)arg_r5;

    CALL_06055F78((void *)0x25C00000, (const void *)0x0606C384, 160);
}
