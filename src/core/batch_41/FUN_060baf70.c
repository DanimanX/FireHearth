/* ROM 0x060BAF70 */
// @func 0x060BAF70 DECOMPILED
#include "sh2.h"

struct dma_com_prm {
    u32 pr;
    u32 dme;
    u32 msk;
};

struct dma_prm {
    u32 src;
    u32 dst;
    u32 cnt;
    u32 dst_add;
    u32 src_add;
    u32 ts;
    u32 ar;
    u32 ie;
    u32 dr;
    u32 msk;
};

struct dma_rem {
    u32 rem;
    u32 src;
    u32 dst;
};

#define DMA_REM (*(struct dma_rem *)0x060C47EC)

extern void FUN_060bda9e(u32 ch);
extern void FUN_060bd950(struct dma_com_prm *cfg);
extern void FUN_060bd998(struct dma_prm *prm, u32 ch);
extern void FUN_060bda8c(u32 ch);
extern void FUN_060b7c28(u32 dst, u32 size);

void FUN_060baf70(u32 ch, u32 dst, s32 dst_inc, u32 src, s32 src_inc, u32 size)
{
    struct dma_com_prm cfg;
    struct dma_prm prm;
    u32 words;

    FUN_060bda9e(ch);

    cfg.pr = 0;
    cfg.dme = 1;
    cfg.msk = 15;
    FUN_060bd950(&cfg);

    words = size >> 2;
    prm.src = src;
    prm.dst = dst;
    prm.cnt = words;

    if (dst_inc > 0) {
        prm.dst_add = 1;
    } else if (dst_inc < 0) {
        prm.dst_add = 2;
    } else {
        prm.dst_add = 0;
    }

    if (src_inc > 0) {
        prm.src_add = 1;
    } else if (src_inc < 0) {
        prm.src_add = 2;
    } else {
        prm.src_add = 0;
    }

    prm.ts = 0x0800;
    prm.ar = 0x0200;
    prm.ie = 0;
    prm.msk = 0x02FF;

    FUN_060bd998(&prm, ch);
    FUN_060bda8c(ch);

    DMA_REM.rem = size & 3;
    DMA_REM.dst = dst + ((words * (u32)dst_inc) << 2);
    DMA_REM.src = src + ((words * (u32)src_inc) << 2);

    FUN_060b7c28(dst, size);
}
