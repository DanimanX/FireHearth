/* Translation unit tu_060b4814 (0x060B4814..0x060B4AE8, 724 bytes)
 *
 * Sega GFS core file operations (GFS_NameToId, GFS_IdToName, GFS_Open,
 * GFS_Close, GFS_Seek, GFS_Tell).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - gfs_name_to_id  (78B): DECOMPILED (PARTIAL 74% of 39 insns)
 *   - FUN_060b4862  (88B): DECOMPILED (PARTIAL 57% of 44 insns; retail range
 *                          includes a 10B mid-function literal pool)
 *   - gfs_open (134B): DECOMPILED (PARTIAL 69% of 67 insns; retail range
 *                          includes a 10B mid-function literal pool)
 *   - gfs_close  (28B): DECOMPILED (PARTIAL 68% of 14 insns)
 *   - FUN_060b4970 (152B): DECOMPILED (PARTIAL 66% of 76 insns; retail range
 *                          includes a 12B mid-function literal pool)
 *   - FUN_060b4a18  (62B): DECOMPILED (PARTIAL 75% of 30 insns)
 */
#include "sh2.h"

extern void FUN_060b4ae8(void *gfs, s32 *sctsize, s32 *nsct, s32 *lastsize);
extern void *FUN_060b546e(void);
extern void FUN_060b54be(void *gfs);
extern s32  FUN_060b553a(s32 code);
extern void *FUN_060b5638(void *gfs, void *dirrec, s32 fid);
extern void FUN_060b5aa8(void *gfs);
extern s32  FUN_060ba26c(void *dir, const s8 *fname, s32 ndir);
extern void *FUN_060ba2c8(s32 fid, void *dir);
extern u8   *FUN_060ba2dc(s32 fid, void *dir);

typedef struct {
    s32 type;           /* +0x00 */
    s32 ndir;           /* +0x04 */
    void *dir;          /* +0x08 */
    s32 nfile;          /* +0x0C */
} GfsDirTbl;

typedef struct {
    u32 pad0[2];                        /* +0x00..+0x07 */
    s32 (*seek)(void *dts, s32 ofs);    /* +0x08 */
    s32 (*tell)(void *dts);             /* +0x0C */
} GfsVtbl;

typedef struct {
    u32 pad0[7];        /* +0x00..+0x1B */
    s32 type;           /* +0x1C */
} GfsDts;

typedef struct {
    u32 pad0[3];        /* +0x00..+0x0B */
    GfsDts dts;         /* +0x0C */
} GfsFile;

#define G_MGR_BASE (*(u8 **)0x060C46C8)

/* ROM 0x060B4814 */
// @func 0x060B4814 DECOMPILED
s32 gfs_name_to_id(const s8 *fname)
{
    GfsDirTbl *dir;
    s32 fid;

    dir = (GfsDirTbl *)(G_MGR_BASE + 0x98);
    if (dir->dir == 0 || dir->type != 1) {
        return FUN_060b553a(-8);
    }
    fid = FUN_060ba26c(dir->dir, fname, dir->ndir);
    if (fid < 0) {
        return FUN_060b553a(-9);
    }
    FUN_060b553a(0);
    return fid;
}

/* ROM 0x060B4862 */
// @func 0x060B4862 DECOMPILED
u8 *FUN_060b4862(s32 fid)
{
    GfsDirTbl *dir;
    u8 *rec;

    dir = (GfsDirTbl *)(G_MGR_BASE + 0x98);
    if (dir->dir == 0 || dir->type != 1) {
        FUN_060b553a(-8);
        return 0;
    }
    if (fid < 0 || dir->nfile <= fid) {
        FUN_060b553a(-9);
        return 0;
    }
    rec = FUN_060ba2dc(fid, dir->dir);
    FUN_060b553a(0);
    return rec + 12;
}

/* ROM 0x060B48C4 */
// @func 0x060B48C4 DECOMPILED
void *gfs_open(s32 fid)
{
    GfsDirTbl *dir;
    void *gfs;
    void *dirrec;

    dir = (GfsDirTbl *)(G_MGR_BASE + 0x98);
    if (dir->dir != 0) {
        if (fid < 0 || fid >= dir->nfile) {
            FUN_060b553a(-10);
            return 0;
        }
    }
    gfs = FUN_060b546e();
    if (gfs == 0) {
        FUN_060b553a(-19);
        return 0;
    }
    if (dir->dir == 0) {
        dirrec = 0;
    } else if (dir->type == 0) {
        dirrec = FUN_060ba2c8(fid, dir->dir);
    } else {
        dirrec = FUN_060ba2dc(fid, dir->dir);
    }
    gfs = FUN_060b5638(gfs, dirrec, fid);
    if (gfs == 0) {
        FUN_060b553a(-10);
    } else {
        FUN_060b553a(0);
    }
    return gfs;
}

/* ROM 0x060B4954 */
// @func 0x060B4954 DECOMPILED
void gfs_close(void *gfs)
{
    if (gfs != 0) {
        FUN_060b54be(gfs);
        FUN_060b5aa8(gfs);
    }
    FUN_060b553a(0);
}

/* ROM 0x060B4970 */
// @func 0x060B4970 DECOMPILED
s32 FUN_060b4970(GfsFile *gfs, s32 ofs, s32 org)
{
    GfsDts *dts;
    GfsVtbl *vtbl;
    s32 nsct;
    s32 ret;

    if (gfs == 0) {
        return FUN_060b553a(-11);
    }
    dts = &gfs->dts;
    vtbl = (GfsVtbl *)(G_MGR_BASE + 4 + (dts->type << 4));
    FUN_060b4ae8(gfs, 0, &nsct, 0);
    if (org == 1) {
        ofs += vtbl->tell(dts);
    } else if (org == 2) {
        ofs += nsct;
    } else if (org != 0) {
        return FUN_060b553a(-13);
    }
    if (ofs < 0) {
        return FUN_060b553a(-12);
    }
    if (ofs > nsct) {
        return FUN_060b553a(-12);
    }
    ret = vtbl->seek(dts, ofs);
    FUN_060b553a(0);
    return ret;
}

/* ROM 0x060B4A18 */
// @func 0x060B4A18 DECOMPILED
s32 FUN_060b4a18(GfsFile *gfs)
{
    GfsDts *dts;
    GfsVtbl *vtbl;
    s32 ret;

    if (gfs == 0) {
        return FUN_060b553a(-11);
    }
    dts = &gfs->dts;
    vtbl = (GfsVtbl *)(G_MGR_BASE + 4 + (dts->type << 4));
    ret = vtbl->tell(dts);
    FUN_060b553a(0);
    return ret;
}
