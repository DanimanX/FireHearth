/* Translation unit tu_060ba3a0 (0x060BA3A0..0x060BA4DC, 316 bytes)
 *
 * Sega GFS ISO-9660 directory reading routines (GFDR / directory entry
 * iteration into GfsDirId and GfsDirName tables, plus iterator init).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060ba3a0 (110B): DECOMPILED (PARTIAL 69% of 55 insns)
 *   - FUN_060ba40e (160B): DECOMPILED (PARTIAL 62% of 80 insns; retail range
 *                          includes a 6B mid-function literal pool)
 *   - FUN_060ba4b4  (30B): DECOMPILED (PARTIAL 67% of 15 insns; identical 30B
 *                          size and instructions, minor SHC 5.0 scheduling)
 */
#include "sh2.h"

extern s32  FUN_060ba708(void *ctx, void *rec);
extern void FUN_060baa2e(void *dst, void *rec);
extern s32  mkr_strncmp(const void *a, const void *b, s32 len);
extern void FUN_060567a4(void *dst, const void *src, s32 len);

typedef struct {
    void *gfs;          /* +0x00 */
    void *buf;          /* +0x04 */
    s32   sct;          /* +0x08 */
    s32   pos;          /* +0x0C */
    s32   nsct;         /* +0x10 */
} GfsDirCtx;

typedef struct {
    u32 pad0[5];        /* +0x00..+0x13 */
    s32 nsct;           /* +0x14 */
} GfsDirDts;

typedef struct {
    u32       pad0[3];  /* +0x00..+0x0B */
    GfsDirDts dts;      /* +0x0C */
} GfsDirFile;

#define G_MGR_BASE (*(u8 **)0x060C46C8)

void FUN_060ba4b4(volatile GfsDirCtx *ctx, GfsDirFile *gfs);

/* ROM 0x060BA3A0 */
// @func 0x060BA3A0 DECOMPILED
s32 FUN_060ba3a0(GfsDirFile *src, u8 *dst, s32 max_count)
{
    u8 rec[28];
    GfsDirCtx ctx;
    s32 count;
    s32 err;

    FUN_060ba4b4(&ctx, src);
    count = 0;
    while (max_count > 0) {
        err = FUN_060ba708(&ctx, rec);
        if (err != 0) {
            return err;
        }
        if (rec[8] == 0) {
            break;
        }
        FUN_060baa2e(dst, rec);
        dst += 12;
        max_count--;
        count++;
    }
    dst -= 12;
    dst[11] |= 1;
    return count;
}

/* ROM 0x060BA40E */
// @func 0x060BA40E DECOMPILED
s32 FUN_060ba40e(GfsDirFile *src, u8 *dst, s32 max_count)
{
    u8 rec[28];
    GfsDirCtx ctx;
    s32 count;
    s32 err;

    FUN_060ba4b4(&ctx, src);
    count = 0;
    while (max_count > 0) {
        err = FUN_060ba708(&ctx, rec);
        if (err != 0) {
            return err;
        }
        if (rec[8] == 0) {
            break;
        }
        if (count <= 2 || mkr_strncmp(dst - 12, rec + 12, 12) != 0) {
            FUN_060baa2e(dst, rec);
            FUN_060567a4(dst + 12, rec + 12, 12);
        }
        dst += 24;
        count++;
        max_count--;
    }
    dst -= 24;
    dst[11] |= 1;
    return count;
}

/* ROM 0x060BA4B4 */
// @func 0x060BA4B4 DECOMPILED
void FUN_060ba4b4(volatile GfsDirCtx *ctx, GfsDirFile *gfs)
{
    GfsDirDts *dts = &gfs->dts;

    ctx->gfs = gfs;
    ctx->buf = G_MGR_BASE + 0x0460;
    ctx->sct = -1;
    ctx->nsct = dts->nsct;
    ctx->pos = 0;
}
