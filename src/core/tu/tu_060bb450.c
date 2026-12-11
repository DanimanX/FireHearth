/* Translation unit tu_060bb450 (0x060BB450..0x060BB554, 260 bytes)
 *
 * GFS file-handle initialization and transfer-limit update.
 */
#include "sh2.h"

typedef struct {
    u32 fad;
    u32 size;
    u8  unit;
    u8  gap;
    u8  fn;
    u8  atr;
} GfsDirId_bb450;

typedef struct {
    u32 fid;
    GfsDirId_bb450 dir;
    u32 unit;
    u32 nsct;
    s32 lsize;
    u32 unk1c[9];
    s32 f40;
    u32 unk44[2];
    u32 f4c;
    u32 f50;
    u32 f54;
    s32 f58;
    u32 f5c;
} GfsFlow_bb450;

extern s32 FUN_060bcb5c(u32 fid, GfsDirId_bb450 *dst);
extern u32 FUN_060bb9b4(s32 attr);
extern s32 FUN_060bbbc0(GfsFlow_bb450 *fh);
extern s32 FUN_060bbcc4(GfsFlow_bb450 *obj, u32 max, u32 flag);

/* ROM 0x060BB450 */
// @func 0x060BB450 DECOMPILED
s32 FUN_060bb450(GfsFlow_bb450 *fh, GfsDirId_bb450 *dir, u32 fid)
{
    u32 size;

    if (dir == 0) {
        fh->fid = fid;
        if (FUN_060bcb5c(fid, &fh->dir) != 0) {
            return 0;
        }
        size = fh->dir.size;
    } else {
        size = dir->size;
        fh->fid = fid;
        fh->dir.fad = dir->fad;
        fh->dir.size = size;
        fh->dir.unit = dir->unit;
        fh->dir.gap = dir->gap;
        fh->dir.fn = dir->fn;
        fh->dir.atr = dir->atr;
    }

    fh->unit = FUN_060bb9b4((u8)fh->dir.atr);
    fh->nsct = (size + 0x07FFU) >> 11;

    if (fh->unit == 0) {
        fh->lsize = 0;
    } else {
        fh->lsize = (2048 - ((s32)size % 2048)) % 2048;
    }

    if (FUN_060bbbc0(fh) == 0) {
        return 0;
    }

    fh->f4c = 0;
    fh->f50 = 0;
    fh->f58 = 0;
    fh->f54 = 0;
    fh->f5c = 0x7FFFFFFFU;
    return 1;
}

/* ROM 0x060BB51E */
// @func 0x060BB51E DECOMPILED
void FUN_060bb51e(GfsFlow_bb450 *obj, u32 limit)
{
    s32 r;

    obj->f54 = limit;
    r = ((s32 (*)(GfsFlow_bb450 *, u32, u32))(void *)FUN_060bbcc4)(obj, 0x7FFFFFFFU, 0);
    if (r < 0) {
        r = 0;
    }
    obj->f58 = r - obj->f40;
}
