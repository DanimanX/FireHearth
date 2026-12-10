/* ROM 0x0601CD1C */
// @func 0x0601CD1C DECOMPILED
#include "sh2.h"

#define G_0609AB12 (*(volatile u8  *)0x0609AB12u)
#define G_060BFBB4 (*(volatile u32 *)0x060BFBB4u)
#define G_060BFBB8 (*(volatile u8  *)0x060BFBB8u)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)
#define G_060BFC30 (*(volatile s8  *)0x060BFC30u)
#define G_060BFC68 (*(volatile u16 *)0x060BFC68u)

extern void *FUN_06055fbc(void *dst, s32 val, s32 len);
extern void FUN_0601cf8c(s32 arg0);
extern void FUN_0601d026(s32 val, s32 slot);
extern void FUN_0601d082(s32 val, s32 slot);
extern void FUN_0601d0b8(s32 val, s32 slot);
extern void FUN_0601d138(s32 val, s32 slot);
extern void FUN_0601d198(s32 arg0);

/* Initializes party/character equipment & status tables for the current stage. */
void FUN_0601cd1c(void)
{
    volatile u8 *base;
    volatile u8 *dst;
    const u8 *src;
    const u8 *stage_tbl;
    const u8 *p;
    u16 saved;
    s32 i;

    G_0609AB12 = 0u;

    if (G_060BFBB4 == 0u) {
        base = (volatile u8 *)0x060BFC4Au;

        for (i = 0; i < 3; i++) {
            dst = base + (s32)(s8)(i * 10);
            FUN_06055fbc((void *)dst, 0, 10);

            src = (const u8 *)(0x0605E066u + (s32)(s8)(i * 7));
            dst[0] = src[0];
            FUN_0601d026((s8)src[1], i);
            FUN_0601d0b8((s8)src[2], i);
            FUN_0601d082((s8)src[3], i);
            FUN_0601d138((s8)src[4], i);
            dst[6] = src[5];
            dst[7] = src[6];
            *(volatile u8 *)(0x060A48FCu + i) = dst[0];
        }

        if (G_060BFBB8 != 0u) {
            stage_tbl = (const u8 *)(0x0605DD84u + (s16)(G_060BFBCC * 9));
            for (i = 0; i < 3; i++) {
                dst = base + (s32)(s8)(i * 10);
                FUN_06055fbc((void *)dst, 0, 10);

                p = stage_tbl + i * 3;
                dst[0] = (u8)((p[0] >> 6) & 3u);
                FUN_0601d026((s32)((p[0] >> 1) & 0x1Fu), i);
                FUN_0601d0b8((s32)((p[0] >> 1) & 0x1Fu), i);
                FUN_0601d082((s32)((p[1] >> 4) & 0x0Fu), i);
                FUN_0601d138((s32)((p[1] >> 4) & 0x0Fu), i);
                dst[5] = (u8)((p[1] >> 1) & 7u);
                dst[6] = (u8)((p[2] >> 6) & 3u);
                dst[7] = 0u;
                *(volatile u8 *)(0x060A48FCu + i) = dst[0];
            }
        }

        G_060BFC68 = 0u;
        FUN_0601cf8c(0);
    } else {
        saved = G_060BFC68;
        G_060BFC68 = 0u;
        FUN_0601cf8c((s32)saved);
    }

    FUN_0601d198((s32)G_060BFC30);
}
