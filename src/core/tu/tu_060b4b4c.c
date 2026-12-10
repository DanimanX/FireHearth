/* Translation unit tu_060b4b4c (0x060B4B4C..0x060B4C60, 276 bytes)
 *
 * Sega GFS file info query (GFS_GetFileInfo) and single-shot file loader
 * (GFS_Load), compiled in retail with SHC 3.x + BSR relaxation.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - gfs_get_file_info (106B): DECOMPILED (74% of 53 insns; identical logic and
 *                          stack frame, external calls use mov.l+jsr instead
 *                          of linker-relaxed bsr)
 *   - gfs_load (156B): DECOMPILED (78% of 78 insns; identical register
 *                          allocation and constants, external calls use
 *                          mov.l+jsr instead of linker-relaxed bsr)
 */
#include "sh2.h"

extern s32 FUN_060b48c4(s32 fid);
extern void FUN_060b4954(void *gfs);
extern s32 FUN_060b4970(void *gfs, s32 off, s32 org);
extern s32 FUN_060b4c60(void *gfs, s32 nsct, void *buf, s32 bsize);
extern s32 FUN_060b553a(s32 code);
extern void FUN_060b5a50(void *dts, s32 *fid, s32 a2, s32 a3,
                         s32 *snum, s32 *lastsize, s32 *fn, u32 *atr);

typedef struct {
    u32 pad0[4];        /* +0x00..+0x0F */
    s32 sctsize;        /* +0x10 */
    s32 nsct;           /* +0x14 */
} GfsDts;

typedef struct {
    u32 pad0[3];        /* +0x00..+0x0B */
    GfsDts dts;         /* +0x0C */
} GfsFile;

#define G_MGR_BASE (*(u8 **)0x060C46C8)

/* ROM 0x060B4B4C */
// @func 0x060B4B4C DECOMPILED
void gfs_get_file_info(GfsFile *gfs, s32 *fid, s32 *fn, s32 *fsize, u32 *atr)
{
    s32 snum;
    s32 lastsize;

    if (gfs == 0) {
        FUN_060b553a(-11);
    } else {
        FUN_060b5a50(&gfs->dts, fid, 0, 0, &snum, &lastsize, fn, atr);
        if (atr != 0) {
            *atr &= ~6u;
        }
        if (fsize != 0) {
            *fsize = ((snum - 1) << 11) + lastsize;
        }
    }
    FUN_060b553a(0);
}

/* ROM 0x060B4BB6 */
// @func 0x060B4BB6 DECOMPILED
s32 gfs_load(s32 fid, s32 off, void *buf, s32 bsize)
{
    GfsFile *gfs;
    GfsDts *dts;
    s32 sctsize;
    s32 unit;
    s32 nsct;
    s32 req;
    s32 ret;

    gfs = (GfsFile *)FUN_060b48c4(fid);
    if (gfs == 0) {
        return *(s32 *)(G_MGR_BASE + 0xC0);
    }
    if (FUN_060b4970(gfs, off, 0) < 0) {
        return FUN_060b553a(-15);
    }
    dts = &gfs->dts;
    sctsize = dts->sctsize;
    unit = sctsize;
    if (unit == 0) {
        unit = 2324;
        sctsize = 2048;
    }
    nsct = dts->nsct - off;
    if (bsize == -1) {
        bsize = unit * nsct;
    }
    req = (bsize + unit - 1) / sctsize;
    if (nsct >= req) {
        nsct = req;
    }
    ret = FUN_060b4c60(gfs, nsct, buf, bsize);
    FUN_060b4954(gfs);
    if (ret >= 0) {
        FUN_060b553a(0);
    }
    return ret;
}
