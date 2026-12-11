/* Translation unit tu_060b55e4 (0x060B55E4..0x060B5770) */
#include "sh2.h"

extern s32  FUN_060b5578(void);
extern void FUN_060baaf4(u8 *p);
extern s32  FUN_060bb450(u8 *p, u32 a, u32 b);
extern s32  FUN_060bb8e2(s32 a, s32 b);
extern s32  FUN_060bc468(void);
extern u8  *FUN_060b546e(void);
extern s32  FUN_060b4c60(u8 *handle, s32 sectors, u32 buf, s32 size);
extern void FUN_060b52c0(u32 *info);
extern s32  FUN_06056708(u32 a, u32 b, s32 len);
extern void gfs_close(u8 *handle);

#define G_060C46C8 (*(u32 *)0x060C46C8)

/* @func 0x060B55E4 DECOMPILED */
void FUN_060b55e4(u32 count)
{
    struct {
        u32 arr[24];
        s32 count;
    } *base;
    s32 old_count;
    s32 i;

    if (count != 0) {
        i = FUN_060b5578();
        if (i != -1) {
            base = (void *)(G_060C46C8 + 52);
            old_count = --base->count;

            for (; i < old_count; i++) {
                base->arr[i] = base->arr[i + 1];
            }

            base->arr[i] = 0;
        }
    }
}

/* @func 0x060B5638 DECOMPILED */
u8 *FUN_060b5638(u8 *p, u32 a, u32 b)
{
    s32 r;

    if (p == 0)
        return 0;

    FUN_060baaf4(p + 108);

    r = FUN_060bb450(p + 12, a, b);
    if (r == 0)
        return 0;

    *(u32 *)(p + 4) = 0;
    *(u32 *)(p + 8) = 0;

    return p;
}

/* @func 0x060B568C DECOMPILED */
s32 FUN_060b568c(u32 buf)
{
    struct {
        u32 f0;
        u32 f4;
        u8 f8;
        u8 f9;
        u8 f10;
        u8 f11;
    } rec;
    u32 err_info[3];
    u8 *handle;
    s32 res;

    switch (FUN_060bb8e2(0, 0)) {
    case 4:
        return -2;
    case 5:
        return -1;
    case 6:
        return -25;
    }

    rec.f0 = (u32)(FUN_060bc468() + 166);
    res = 2048;
    rec.f4 = (u32)res;
    rec.f10 = rec.f11 = rec.f8 = rec.f9 = 0;

    handle = FUN_060b5638(FUN_060b546e(), (u32)&rec, 0);
    if (handle != 0) {
        if (FUN_060b4c60(handle, 1, buf, 2048) != 2048) {
            return -1;
        }
        FUN_060b52c0(err_info);
        res = (s32)err_info[2];
    }

    if (res == 0) {
        if (FUN_06056708(buf, 0x060C58C4u, 6) != 0) {
            res = -3;
        }
    }

    gfs_close(handle);
    return res;
}
