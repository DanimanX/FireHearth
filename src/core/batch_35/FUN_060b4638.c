/* ROM 0x060B4638 */
// @func 0x060B4638 DECOMPILED
#include "sh2.h"

extern void FUN_060b5368(s32 open_max);
extern s32  FUN_060bb3ac(s32 flag);
extern s32  FUN_060b553a(s32 err);
extern s32  FUN_060ba318(void);
extern s32  FUN_060b5810(u32 *dirtbl);
extern void FUN_060b47c2(u32 *dirtbl);

typedef void (*scu_imask_fn)(u32 and_mask, u32 or_mask);

#define SYS_CHGSCUIM (*(scu_imask_fn *)0x06000344)
#define G_060C46C8   (*(u8 **)0x060C46C8)

/* Initializes the GFS file system manager (SBL GFS_Init).  Validates open_max
 * (1..24), 4-byte alignment of work, and optional dirtbl fields, unmasks the
 * SCU interrupt bit via BIOS vector 0x06000344, initializes the manager and
 * directory table, and returns the directory entry count or a negative error. */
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

    FUN_060b47c2(dirtbl);
    FUN_060b553a(0);
    return ret;
}
