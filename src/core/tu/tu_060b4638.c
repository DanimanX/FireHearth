/* Translation unit tu_060b4638 (0x060B4638..0x060B4814) */
#include "sh2.h"

extern void FUN_060b5368(s32 open_max);
extern s32  FUN_060bb3ac(s32 flag);
extern s32  FUN_060b553a(s32 err);
extern s32  FUN_060ba318(void);
extern s32  FUN_060b5810(u32 *dirtbl);
extern void *gfs_open(s32 fid);
extern void FUN_060b4ae8(void *gfs, u32 *sctsize, u32 *nsct, u32 *lastsize);
extern s32  FUN_060ba324(s32 arg);
extern s32  FUN_060ba1fc(void *gfs, u32 *desc, u32 d);
extern void gfs_close(void *gfs);
extern u32  FUN_060b540c(void);

u32 FUN_060b47c2(u32 arg);

typedef void (*scu_imask_fn)(u32 and_mask, u32 or_mask);

typedef struct {
    u32 w[3];
} DirInfo_060b47c2;

#define SYS_CHGSCUIM  (*(scu_imask_fn *)0x06000344)
#define G_060C46C8    (*(u8 **)0x060C46C8)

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
s32 FUN_060b4724(s32 fid, u32 *buf)
{
    void *gfs;
    u32 nsct;
    s32 ret;

    if (buf == (u32 *)0) {
        if (*(u32 *)(G_060C46C8 + 0xA0) != 0) {
            return FUN_060b553a(-7);
        }
        ret = FUN_060ba324(fid);
        if (ret < 0) {
            return FUN_060b553a(ret);
        }
        return ret;
    }

    gfs = gfs_open(fid);
    if (gfs == (void *)0) {
        return *(s32 *)(G_060C46C8 + 0xC0);
    }

    FUN_060b4ae8(gfs, (u32 *)0, &nsct, (u32 *)0);
    ret = FUN_060ba1fc(gfs, buf, nsct);
    gfs_close(gfs);
    return ret;
}

/* @func 0x060B47C2 DECOMPILED */
u32 FUN_060b47c2(u32 arg)
{
    u8 *p = G_060C46C8 + 0x98;

    if (arg == 0) {
        if (*(u32 *)(p + 8) != 0) {
            return (u32)FUN_060b553a(-7);
        }
        *(u32 *)(p + 8) = 0;
        *(u32 *)(p + 12) = 0;
        *(u32 *)(p + 4) = 0;
    } else {
        *(DirInfo_060b47c2 *)p = *(const DirInfo_060b47c2 *)arg;
        *(u32 *)(p + 12) = FUN_060b540c();
    }

    return (u32)FUN_060b553a(0);
}
