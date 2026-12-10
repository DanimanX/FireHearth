/* Translation unit tu_060bda8c (0x060BDA8C..0x060BDB64, 216 bytes)
 *
 * SH-2 on-chip DMAC helpers (channel enable/disable, DMAOR disable/status,
 * channel transfer-end status, and 32-bit DMA memory copy) plus unlisted
 * DMAOR disable helper at 0x060BDAB0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bda8c (18B): DECOMPILED (72%; SHC 5.0 uses `or #1,r0` vs retail
 *     `mov #1,r3; or r3,r4`).
 *   - FUN_060bda9e (18B): DECOMPILED (89%; exact 9 insns, `mov #-2` scheduled
 *     after `add #-116`).
 *   - FUN_060bdab0 (12B, unlisted): exact 6 insns (`mov #-80`/`mov #-2`/`and`).
 *   - FUN_060bdabc (18B): DECOMPILED (72%; exact 9 insns, load scheduled before
 *     `mov #4`).
 *   - FUN_060bdace (14B): DECOMPILED (64%; SHC 5.0 uses `and #2,r0` in delay
 *     slot vs retail `mov #2,r0; ...; and r4,r0`).
 *   - FUN_060bdadc (108B): DECOMPILED (65%; SHC 5.0 -speed inlines same-TU
 *     FUN_060bda9e(0) and FUN_060bda8c(0); without -speed emits exact 64B stack
 *     frame and layout).
 */
#include "sh2.h"

#define DMAC_CHCR(ch) (*(volatile u32 *)(0xFFFFFF8Cu + ((ch) << 4)))
#define DMAC_DMAOR    (*(volatile u32 *)0xFFFFFFB0u)

#define G_060C47FC    (*(u32 *)0x060C47FC)
#define G_060C4800    (*(u32 *)0x060C4800)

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

extern void FUN_060bd950(struct dma_com_prm *com_prm);
extern void FUN_060bd998(struct dma_prm *prm, u32 ch);

/* ROM 0x060BDA8C */
// @func 0x060BDA8C DECOMPILED
void FUN_060bda8c(u32 ch)
{
    DMAC_CHCR(ch) |= 1u;
}

/* ROM 0x060BDA9E */
// @func 0x060BDA9E DECOMPILED
void FUN_060bda9e(u32 ch)
{
    DMAC_CHCR(ch) &= ~1u;
}

/* ROM 0x060BDAB0 (unlisted in symbols.txt; clears DMAOR DME bit) */
void FUN_060bdab0(void)
{
    DMAC_DMAOR &= ~1u;
}

/* ROM 0x060BDABC */
// @func 0x060BDABC DECOMPILED
void FUN_060bdabc(u32 *out)
{
    u32 status = DMAC_DMAOR;

    out[0] = status & 4u;
    out[1] = status & 2u;
}

/* ROM 0x060BDACE */
// @func 0x060BDACE DECOMPILED
u32 FUN_060bdace(u32 ch)
{
    return DMAC_CHCR(ch) & 2u;
}

/* ROM 0x060BDADC */
// @func 0x060BDADC DECOMPILED
void FUN_060bdadc(u32 dst, u32 src, u32 cnt)
{
    struct dma_com_prm com_prm;
    struct dma_prm prm;

    FUN_060bda9e(0);

    com_prm.pr = 0;
    com_prm.dme = 1;
    com_prm.msk = 15;
    FUN_060bd950(&com_prm);

    prm.src = src;
    prm.dst = dst;
    prm.cnt = cnt;
    prm.dst_add = 1;
    prm.src_add = 1;
    prm.ts = 0x0800;
    prm.ar = 0x0200;
    prm.ie = 0;
    prm.msk = 0x02FF;
    FUN_060bd998(&prm, 0);

    FUN_060bda8c(0);

    G_060C47FC = dst;
    G_060C4800 = cnt << 2;
}
