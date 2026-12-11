/* Translation unit tu_0602c920 (0x0602C920..0x0602CDAE)
 *
 * VDP1/sound table initialization, status getters, table upload,
 * record lookup, and GFS file loader.
 */
#include "sh2.h"

extern void FUN_060b2f44(s32);
extern u8 FUN_060b2a7c(s32);
extern s32 gfs_name_to_id(s8 *);
extern void FUN_06006e04(u32, s8 *);
extern u32 gfs_open(s32);
extern void FUN_060b4ae8(u32, s32 *, s32 *, s32 *);
extern void * FUN_06006648(s32);
extern void FUN_060b4c60(u32, s32, void *, s32);
extern void gfs_close(u32);
typedef struct {
    s32 key;
    u32 val;
} Rec_0602c9e4;

#define CALL_060B2F44       FUN_060b2f44
#define CALL_060B2A7C       FUN_060b2a7c
#define CALL_GFS_NAME_TO_ID gfs_name_to_id
#define CALL_06006E04       FUN_06006e04
#define CALL_GFS_OPEN       gfs_open
#define CALL_060B4AE8       FUN_060b4ae8
#define CALL_06006648       FUN_06006648
#define CALL_060B4C60       FUN_060b4c60
#define CALL_GFS_CLOSE      gfs_close

/* ROM 0x0602C920 */
// @func 0x0602C920 DECOMPILED
void FUN_0602c920(void)
{
    s32 i;

    for (i = 1; i < 7; i++) {
        CALL_060B2F44(i);
        ((volatile u16 *)0x25A00780)[i] = 0;
    }
}

/* ROM 0x0602C970 (unlisted helper in symbols.txt) */
s16 FUN_0602c970(void)
{
    return *(s16 *)0x0609D134;
}

/* ROM 0x0602C976 */
// @func 0x0602C976 MATCHING
s8 FUN_0602c976(void)
{
    return *(s8 *)0x0609D136;
}

/* ROM 0x0602C97C */
// @func 0x0602C97C DECOMPILED
void FUN_0602c97c(u8 arg)
{
    u32 *src = (u32 *)(0x06069EA0 + (u32)arg * 96);
    u32 *dst = *(u32 **)0x060A4910;
    s32 n;
    s32 i;

    n = 12;
    while (n--) {
        *dst++ = *src++;
        *dst++ = *src++ & 0x00FFFFFFu;
    }
    *dst = 0xFFFFFFFFu;

    i = 0;
    while (i++ < 100 && CALL_060B2A7C(0) != 0) {
    }

    *(u16 *)0x0609D134 = arg;
}

/* ROM 0x0602C9E4 */
// @func 0x0602C9E4 MATCHING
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

    if ((fid = CALL_GFS_NAME_TO_ID(name)) < 0) {
        CALL_06006E04(0x060A7DF0, name);
        fid = 0;
    }

    while ((gfs = CALL_GFS_OPEN(fid)) == 0) {
    }

    CALL_060B4AE8(gfs, &sctsize, &nsct, &lastsize);

    size = (nsct - 1) * sctsize + lastsize;
    if ((buf = CALL_06006648(size)) == 0) {
        for (;;) {
        }
    }

    CALL_060B4C60(gfs, nsct, buf, size);
    CALL_GFS_CLOSE(gfs);

    return buf;
}
