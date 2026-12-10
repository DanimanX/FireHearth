/* ROM 0x060BB450 */
// @func 0x060BB450 DECOMPILED
#include "sh2.h"

/* Initializes a GFS file handle structure at fh from either a directory
 * entry dir (when non-NULL) or by looking up fid via FUN_060bcb5c. Computes
 * unit size via FUN_060bb9b4, sector count, and 2048-byte sector padding,
 * then initializes the stream via FUN_060bbbc0 and sets default read state.
 * Returns 1 on success, 0 on failure. */
extern s32 FUN_060bcb5c(u32 fid, u8 *dst);
extern u32 FUN_060bb9b4(u8 attr);
extern s32 FUN_060bbbc0(u8 *fh);

s32 FUN_060bb450(u8 *fh, u8 *dir, u32 fid)
{
    u32 size;
    u32 unit;

    if (dir == 0) {
        *(u32 *)(fh + 0) = fid;
        if (FUN_060bcb5c(fid, fh + 4) != 0) {
            return 0;
        }
        size = *(u32 *)(fh + 8);
    } else {
        size = *(u32 *)(dir + 4);
        *(u32 *)(fh + 0) = fid;
        *(u32 *)(fh + 4) = *(u32 *)(dir + 0);
        *(u32 *)(fh + 8) = size;
        fh[12] = dir[8];
        fh[13] = dir[9];
        fh[14] = dir[10];
        fh[15] = dir[11];
    }

    unit = FUN_060bb9b4(dir[11]);
    *(u32 *)(fh + 16) = unit;
    *(u32 *)(fh + 20) = (size + 0x07FFU) >> 11;

    if (unit == 0) {
        *(u32 *)(fh + 24) = 0;
    } else {
        *(s32 *)(fh + 24) = (2048 - ((s32)size % 2048)) % 2048;
    }

    if (FUN_060bbbc0(fh) == 0) {
        return 0;
    }

    *(u32 *)(fh + 76) = 0;
    *(u32 *)(fh + 80) = 0;
    *(u32 *)(fh + 88) = 0;
    *(u32 *)(fh + 84) = 0;
    *(u32 *)(fh + 92) = 0x7FFFFFFFU;
    return 1;
}
