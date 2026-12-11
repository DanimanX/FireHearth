/* Translation unit tu_060bb0f8 (0x060BB0F8..0x060BB378, 640 bytes)
 *
 * Sega GFS transfer/DMA helpers (libgfs, compiled in retail with SHC 3.x):
 * strided copy, transfer completion/step/reset dispatchers, byte-tail copy,
 * remaining-byte calculation, and transfer block allocation. Also includes the
 * two unlisted 4-byte helpers at 0x060BB140 and 0x060BB334.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - caseD_20      (72B): DECOMPILED (65% of 36 insns; same loop and tail
 *                          bra to FUN_060bb2f0, SHC 5.0 reschedules prologue)
 *   - FUN_060bb144  (82B): DECOMPILED (26% against overlapping 0xCC symbol
 *                          span in symbols.txt; actual body matches logic)
 *   - FUN_060bb196 (192B): DECOMPILED (67% of 96 insns; identical mode-4 and
 *                          DMA table dispatch, SHC 5.0 reschedules loads)
 *   - FUN_060bb278  (92B): DECOMPILED (58% of 46 insns; identical dispatch,
 *                          SHC 5.0 uses stack slot instead of saving r14)
 *   - FUN_060bb2f0  (38B): DECOMPILED (82% of 19 insns; SHC 5.0 simplifies
 *                          initial loop guard to cmp/pl)
 *   - FUN_060bb338  (18B): DECOMPILED (83% of 9 insns; exact size, SHC 5.0
 *                          schedules @(8,r4) load into mul.l latency slot)
 *   - FUN_060bb34a  (40B): DECOMPILED (79% of 19 insns; exact size, SHC 5.0
 *                          reorders pool loads and hoists return-value mov)
 */
#include "sh2.h"

extern s32 FUN_060baaa4(u32 *src_desc, u8 *ctx_hdr);

typedef s32 (*TrCheckFn)(void);
typedef s32 (*TrMode4Fn)(u32 arg0, u32 arg1);
typedef void (*TrXferFn)(u32 dst, u32 dst_stride, u32 src, u32 src_stride, u32 len);

typedef struct {
    s32 f_00;       /* +0x00 */
    s32 f_04;       /* +0x04 */
    s32 f_08;       /* +0x08 */
    s32 pad0c[8];   /* +0x0C..+0x28 */
    s32 f_2c;       /* +0x2C */
} Obj_060bb338;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 busy;
} Blk_060bb34a;

#define G_060C46C8   (*(u8 **)0x060C46C8)
#define G_060C5960   ((u32)0x060C5960)
#define G_060C5984   (*(TrCheckFn *)0x060C5984)
#define G_060C598C   (*(TrCheckFn *)0x060C598C)

void FUN_060bb2f0(s32 n, u8 *dst, const u32 *src);

/* ROM 0x060BB0F8 */
// @func 0x060BB0F8 DECOMPILED
void caseD_20(u32 *dst, u32 dstride, u32 *src, u32 srcstride, u32 n)
{
    u32 count;
    u32 i;

    if (dst == 0) {
        return;
    }

    count = n >> 2;
    for (i = 0; i < count; i++) {
        *dst = *src;
        dst += dstride;
        src += srcstride;
    }

    FUN_060bb2f0((s32)(n & 3u), (u8 *)dst, src);
}

/* ROM 0x060BB140 (unlisted in config/symbols.txt; 4 bytes) */
s32 FUN_060bb140(void)
{
    return 0;
}

/* ROM 0x060BB144 */
// @func 0x060BB144 DECOMPILED
s32 FUN_060bb144(u8 *tr)
{
    s32 mode;
    u32 dst;
    u32 addr;
    TrCheckFn fn;

    mode = *(s32 *)(tr + 56);
    dst = **(u32 **)(tr + 16);
    if (mode == 4) {
        return 1;
    }

    addr = dst & 0x0FFFFFFFu;
    if ((addr >= 0x00200000u && addr < 0x00300000u) ||
        (addr >= 0x02000000u && addr < 0x05900000u)) {
        return G_060C5984();
    }

    fn = *(TrCheckFn *)(G_060C5960 + (s32)(s8)((s8)mode * 12));
    return fn();
}

/* ROM 0x060BB196 */
// @func 0x060BB196 DECOMPILED
s32 FUN_060bb196(u8 *ctx)
{
    u8 *sub;
    u32 *src_desc;
    u32 *dst_desc;
    s32 mode;
    s32 ret;
    u32 prod;
    u32 dst;
    u32 dst_stride;
    u32 src;
    u32 src_stride;
    u32 len;
    u32 masked;
    s8 tbl_idx;
    s8 tbl_off;
    TrXferFn xfer;

    sub = ctx + 108;
    src_desc = *(u32 **)(sub + 12);
    dst_desc = *(u32 **)(sub + 16);
    mode = *(s32 *)(sub + 56);

    if (mode == 4) {
        ret = ((TrMode4Fn)(*(u32 *)(sub + 40)))(*(u32 *)(sub + 36), src_desc[3]);
        if (ret < 0) {
            src_desc[2] = (u32)ret;
            return 0;
        }
        src_desc[3] = (u32)ret;
        dst_desc[3] = (u32)ret;
        prod = *(u32 *)(sub + 44) * (u32)ret;
        src_desc[2] = prod;
        dst_desc[2] = prod;
        *(u32 *)(sub + 32) = prod;
        return 1;
    }

    if (*(u32 *)(sub + 32) == 0) {
        if (FUN_060baaa4(src_desc, ctx + 12) == 0) {
            return 0;
        }
    }

    src_stride = src_desc[1];
    src = src_desc[0] + *(u32 *)(sub + 32) * src_stride;
    dst_stride = dst_desc[1];
    dst = dst_desc[0];
    len = dst_desc[2];

    masked = dst & 0x0FFFFFFFu;
    if ((masked >= 0x00200000u && masked < 0x00300000u) ||
        (masked >= 0x02000000u && masked < 0x05900000u)) {
        tbl_idx = 3;
    } else {
        tbl_idx = (s8)(*(s32 *)(sub + 56));
    }

    tbl_off = (s8)((tbl_idx << 2) + (tbl_idx << 3));
    xfer = *(TrXferFn *)(G_060C5960 + (s32)tbl_off + 4);
    xfer(dst, dst_stride, src, src_stride, len);

    *(u32 *)(sub + 32) += len;
    return 1;
}

/* ROM 0x060BB278 */
// @func 0x060BB278 DECOMPILED
s32 FUN_060bb278(u32 *obj)
{
    u32 sel = obj[14];
    u32 ptr = obj[4];
    u32 v = *(u32 *)ptr;
    u32 a;
    TrCheckFn fn;

    if (sel == 4) {
        return (*(s32 *)(ptr + 12) >= 0) ? 0 : 1;
    }

    a = v & 0x0FFFFFFFu;
    if ((a >= 0x00200000u && a < 0x00300000u) ||
        (a >= 0x02000000u && a < 0x05900000u)) {
        return G_060C598C();
    }

    fn = *(TrCheckFn *)(G_060C5960 + (s32)(s8)(12 * (s8)sel) + 8);
    return fn();
}

/* ROM 0x060BB2F0 */
// @func 0x060BB2F0 DECOMPILED
void FUN_060bb2f0(s32 n, u8 *dst, const u32 *src)
{
    u32 word;
    s32 i;

    if (n > 0) {
        u8 *d = dst;

        word = *src;
        for (i = 0; i < n; i++) {
            *d++ = ((const u8 *)&word)[i];
        }
    }
}

/* ROM 0x060BB334 (unlisted in config/symbols.txt; 4 bytes) */
s32 FUN_060bb334(u32 *p)
{
    return (s32)p[2];
}

/* ROM 0x060BB338 */
// @func 0x060BB338 DECOMPILED
s32 FUN_060bb338(Obj_060bb338 *p)
{
    s32 a = p->f_04;
    s32 b = p->f_2c;
    s32 c = p->f_08;
    return a * b - c;
}

/* ROM 0x060BB34A */
// @func 0x060BB34A DECOMPILED
Blk_060bb34a *FUN_060bb34a(u32 *src, u32 arg)
{
    Blk_060bb34a *blk = (Blk_060bb34a *)(G_060C46C8 + 0x44C);

    if (blk->busy != 0) {
        return 0;
    }
    blk->f00 = src[0] + src[2];
    blk->f04 = 1;
    blk->f08 = arg;
    blk->busy = 1;
    return blk;
}

extern void FUN_060b5bc4(u32 *prm, u32 ch);
extern void FUN_060b5c24(u32 ch);
extern void FUN_060b7c28(u32 addr, u32 len);

/* Unlisted GFTR transfer table helpers (0x060C5960 table) */
s32 FUN_060baeb0(void) { return 1; }
s32 FUN_060bb098(void) { return 1; }
s32 FUN_060bb0c6(void) { return 1; }
s32 FUN_060bb0f4(void) { return 1; }
s32 FUN_060bb0c2(void) { return 0; }
s32 FUN_060bb0f0(void) { return 0; }

void FUN_060baeb4(u32 dst, u32 dstride, u32 src, u32 sstride, u32 n)
{
    u32 prm[10];
    u32 masked;

    if (dst == 0) {
        return;
    }
    prm[0] = src;
    prm[1] = dst;
    prm[2] = n;
    prm[3] = (sstride != 0) ? 0x0100u : 0u;
    if (dstride == 0) {
        prm[4] = 0;
    } else {
        masked = dst & 0x0FFFFFFFu;
        prm[4] = (masked >= 0x05A00000u && masked < 0x05FE0000u) ? 1u : 2u;
    }
    prm[5] = 0;
    prm[6] = 0;
    prm[7] = 0;
    prm[8] = 7;
    prm[9] = 3;
    FUN_060b5bc4(prm, 0);
    FUN_060b5c24(0);
    FUN_060b7c28(dst, n);
}

void FUN_060bb09c(u32 *dst, u32 dstride, u32 *src, u32 sstride, u32 n)
{
    caseD_20(dst, dstride, src, sstride, n);
}

void FUN_060bb0ca(u32 *dst, u32 dstride, u32 *src, u32 sstride, u32 n)
{
    caseD_20(dst, dstride, src, sstride, n);
}
