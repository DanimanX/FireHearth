/* Translation unit tu_0602c920 (0x0602C920..0x0602CDAE)
 *
 * VDP1/sound table initialization, status getters, table upload,
 * record lookup, and GFS file loader.
 */
#include "sh2.h"

typedef struct {
    s32 key;
    u32 val;
} Rec_0602c9e4;

extern void FUN_060b2f44(s32 index);
extern u8   FUN_060b2a7c(s32 x);
extern s32  gfs_name_to_id(s8 *name);
extern void FUN_06006e04(u32 fmt, s8 *name);
extern u32  gfs_open(s32 fid);
extern void FUN_060b4ae8(u32 gfs, s32 *sctsize, s32 *nsct, s32 *lastsize);
extern void *FUN_06006648(s32 size);
extern void FUN_060b4c60(u32 gfs, s32 nsct, void *buf, s32 size);
extern void gfs_close(u32 gfs);

/* ROM 0x0602C920 */
// @func 0x0602C920 DECOMPILED
void FUN_0602c920(void)
{
    s32 i;

    for (i = 1; i < 7; i++) {
        FUN_060b2f44(i);
        ((u16 *)0x25A00780)[i] = 0;
    }
}

/* ROM 0x0602C970 (unlisted helper in symbols.txt) */
s16 FUN_0602c970(void)
{
    return *(s16 *)0x0609D134;
}

/* ROM 0x0602C976 */
// @func 0x0602C976 DECOMPILED
s8 FUN_0602c976(void)
{
    return *(s8 *)0x0609D136;
}

/* ROM 0x0602C97C */
// @func 0x0602C97C DECOMPILED
void FUN_0602c97c(u8 arg)
{
    u32 *dst = *(u32 **)0x060A4910;
    u32 *src = (u32 *)(0x06069EA0 + (u32)arg * 96);
    s32 n;
    s32 i;

    n = 12;
    while (n--) {
        *dst++ = *src++;
        *dst++ = *src++ & 0x00FFFFFFu;
    }
    *dst = 0xFFFFFFFFu;

    i = 0;
    while (i++ < 100 && FUN_060b2a7c(0) != 0) {
    }

    *(u16 *)0x0609D134 = arg;
}

/* ROM 0x0602C9E4 */
// @func 0x0602C9E4 DECOMPILED
Rec_0602c9e4 *FUN_0602c9e4(u8 id)
{
    Rec_0602c9e4 *p = *(Rec_0602c9e4 **)0x060A4914;
    s32 w;

    while ((w = p->key) >= 0) {
        if ((s8)((u32)w >> 24) == id) {
            return p;
        }
        p++;
    }
    return 0;
}

/* ROM 0x0602CA08 */
// @func 0x0602CA08 DECOMPILED
void *FUN_0602ca08(s8 *name)
{
    s32 fid;
    u32 gfs;
    void *buf;
    s32 size;
    s32 nsct;
    s32 sctsize;
    s32 lastsize;

    fid = gfs_name_to_id(name);
    if (fid < 0) {
        FUN_06006e04(0x060A7DF0, name);
    }

    while ((gfs = gfs_open(fid)) == 0) {
    }

    FUN_060b4ae8(gfs, &sctsize, &nsct, &lastsize);

    size = (nsct - 1) * sctsize + lastsize;
    buf = FUN_06006648(size);
    if (buf == 0) {
        for (;;) {
        }
    }

    FUN_060b4c60(gfs, nsct, buf, size);
    gfs_close(gfs);

    return buf;
}
