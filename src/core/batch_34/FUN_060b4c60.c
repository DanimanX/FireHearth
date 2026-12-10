/* ROM 0x060B4C60 */
// @func 0x060B4C60 DECOMPILED
#include "sh2.h"

/* Synchronous GFS file read (GFS_Fread).
 * Initiates an asynchronous read via FUN_060b4d90, polls FUN_060b4ffe until
 * completion or error with a 3000-iteration timeout when the CD drive is not
 * actively reading, restores *(s32 *)(gfs+104), and returns the byte count. */
extern s32  FUN_060b553a(s32 err_code);
extern s32  FUN_060b519e(u8 *gfs, s32 para);
extern s32  FUN_060b4d90(u8 *gfs, s32 nsct, void *buf, s32 bsize);
extern void gfs_get_file_info(u8 *gfs, s32 a1, s32 a2, s32 a3, u32 *atr);
extern s32  FUN_060b4ffe(u8 *gfs);
extern void FUN_060bc840(u8 *cd_stat);
extern void FUN_060bd8f4(void);
extern void FUN_060b4f6c(u8 *gfs, s32 *stat, s32 *nbyte);

s32 FUN_060b4c60(u8 *gfs, s32 nsct, void *buf, s32 bsize)
{
    u8  *base;
    s32  old_para;
    s32  err;
    s32  timer;
    s32  nbyte;
    s32  stat;
    u32  atr;
    u8   cd_stat[12];

    if (gfs == (u8 *)0) {
        return FUN_060b553a(-11);
    }

    base = gfs + 12;
    old_para = FUN_060b519e(gfs, 0x7FFFFFFF);
    if (old_para != 0) {
        old_para = 0x7FFFFFFF;
    }

    err = FUN_060b4d90(gfs, nsct, buf, bsize);
    if (err != 0) {
        *(s32 *)(base + 92) = old_para;
        return err;
    }

    gfs_get_file_info(gfs, 0, 0, 0, &atr);
    timer = -1;

    for (;;) {
        err = FUN_060b4ffe(gfs);
        if (err == 0) {
            break;
        }
        if (err < 0) {
            *(s32 *)(base + 92) = old_para;
            return err;
        }
        if (*(s32 *)(gfs + 108 + 52) == 6) {
            break;
        }

        if (*(s32 *)(base + 28) == 0) {
            if (timer < 0) {
                FUN_060bc840(cd_stat);
                if ((cd_stat[0] & 15) != 2 && (atr & 64) == 0) {
                    timer = 0;
                }
            }

            FUN_060bd8f4();

            if (timer > 3000) {
                FUN_060b4f6c(gfs, &stat, &nbyte);
                if (nbyte <= 0) {
                    *(s32 *)(base + 92) = old_para;
                    return FUN_060b553a(-22);
                }
            }

            if (timer >= 0) {
                timer++;
            }
        }
    }

    FUN_060b4f6c(gfs, &stat, &nbyte);
    FUN_060b553a(0);
    *(s32 *)(base + 92) = old_para;
    return nbyte;
}
