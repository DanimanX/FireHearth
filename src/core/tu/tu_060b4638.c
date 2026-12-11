/* Translation unit tu_060b4638 (0x060B4638..0x060B4814) */
#include "sh2.h"

extern void FUN_060b5368(s32 open_max);
extern s32  FUN_060bb3ac(s32 flag);
extern s32  FUN_060b553a(s32 err);
extern s32  FUN_060ba318(void);
extern s32  FUN_060b5810(u32 *dirtbl);
extern u32  gfs_open(void);
extern u32  FUN_060b4ae8(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32  FUN_060b540c(void);
extern void FUN_06055c34(u32 count, void *dst, const void *src);

u32 FUN_060b47c2(u32 arg);

typedef void (*scu_imask_fn)(u32 and_mask, u32 or_mask);

#define SYS_CHGSCUIM  (*(scu_imask_fn *)0x06000344)
#define G_060C46C8    (*(u8 **)0x060C46C8)
#define HIGH_WORK_RAM (*(u32 *)0x060C46C8)
#define OFFSET_00A0   (*(u16 *)0x060B4764)
#define PTR_FUN_A324  (*(u32 *)0x060B4774)
#define G_060C46C8_VOL (*(volatile u32 *)0x060C46C8)

/* @func 0x060B4638 DECOMPILED */
s32 FUN_060b4638(s32 open_max, u8 *work, u32 *dirtbl)
{
    s32 err;
    s32 ret;

    if (open_max < 1 || open_max > 24) {
        return -5;
    }
    if (((u32)work & 3u) != 0) {
        return -21;
    }
    if (dirtbl != (u32 *)0) {
        if ((dirtbl[0] != 0 && dirtbl[0] != 1) ||
            (s32)dirtbl[1] < 2 ||
            dirtbl[2] == 0) {
            return -4;
        }
    }

    SYS_CHGSCUIM(0xFFFFF7FFu, 0);
    G_060C46C8 = work;
    FUN_060b5368(open_max);

    err = FUN_060bb3ac((dirtbl == (u32 *)0) ? 1 : 0);
    if (err != 0) {
        return FUN_060b553a(err);
    }

    if ((*(u32 *)(G_060C46C8 + 196) & 1u) == 0) {
        return FUN_060b553a(-2);
    }

    if (dirtbl == (u32 *)0) {
        ret = FUN_060ba318();
        if (ret < 0) {
            return FUN_060b553a(-7);
        }
    } else {
        ret = FUN_060b5810(dirtbl);
        if (ret <= 0) {
            return FUN_060b553a(ret);
        }
    }

    FUN_060b47c2((u32)dirtbl);
    FUN_060b553a(0);
    return ret;
}

/* @func 0x060B4724 DECOMPILED */
u32 FUN_060b4724(u32 param_r5)
{
    u32 result;
    u32 base;
    u32 flag;
    u32 frame_slot;
    u32 *sp;

    if (param_r5) {
        base = HIGH_WORK_RAM;
        flag = *(u32 *)(base + OFFSET_00A0);
        if (!(flag & 1)) {
            result = (u32)FUN_060b553a((s32)0xFFFFFFFE);
            return result;
        }
        result = ((u32 (*)(void))PTR_FUN_A324)();
        if ((s32)result >= 0) {
            return result;
        }
        FUN_060b553a(0);
        return result;
    }

    result = gfs_open();
    if (!result) {
        base = HIGH_WORK_RAM;
        return *(u32 *)(base + OFFSET_00A0);
    }

    /* Stack frame slot address passed to FUN_060b4ae8 (replaces GCC __builtin_frame_address(0)). */
    sp = &frame_slot;
    FUN_060b4ae8(0, (u32)(sp + 1), result, 0);
    return 0;
}

/* @func 0x060B47C2 DECOMPILED */
u32 FUN_060b47c2(u32 arg)
{
    u8 *p = (u8 *)(G_060C46C8_VOL + 0x98);

    if (arg == 0) {
        if (sh2_rd32((u32)p + 8) != 0)
            return (u32)FUN_060b553a(-7);
        *(u32 *)(p + 8) = 0;
        *(u32 *)(p + 12) = 0;
        *(u32 *)(p + 4) = 0;
    } else {
        FUN_06055c34(12, p, (const void *)arg);
        *(u32 *)(p + 12) = FUN_060b540c();
    }

    return (u32)FUN_060b553a(0);
}
