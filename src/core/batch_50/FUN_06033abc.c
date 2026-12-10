/* ROM 0x06033ABC */
// @func 0x06033ABC DECOMPILED
#include "sh2.h"

extern s32  FUN_06006810(void *name, void *dst);
extern void FUN_06042e00(void *msg);
extern void FUN_06042e04(void);
extern void FUN_06007ac8(u16 dst_idx, u16 count, const void *src);
extern void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                         u16 width, u16 height, const void *src);

#define TRACE_IDX (*(volatile u8 *)0x0607AF8C)
#define TRACE_BUF ((volatile u32 *)0x060A6CE8)
#define TRACE_LOG(v) (TRACE_BUF[TRACE_IDX++] = (u32)(v))

void FUN_06033abc(void)
{
    u8 *base;
    s8 *attr_tbl;
    u16 idx;
    u32 off;
    u8 *hdr;
    u8 *pal;
    u8 *pix;
    u16 slot;
    u16 color;
    void (*chg_scuim)(s32 and_mask, s32 or_mask);

    base = (u8 *)0x00290000;
    *(volatile u16 *)0x06074430 = 0x04F6;
    TRACE_LOG(0x000204F6U);
    *(volatile u16 *)0x06074430 = 0x04F7;
    TRACE_LOG(0x000204F7U);
    *(volatile u16 *)0x06074430 = 0x04F8;
    TRACE_LOG(0x000204F8U);
    *(volatile u16 *)0x06074430 = 0x04F9;
    TRACE_LOG(0x000204F9U);
    TRACE_LOG(0x000204FAU);

    chg_scuim = *(void (**)(s32, s32))0x06000344;
    chg_scuim(-1, 0x0103);

    if (FUN_06006810((void *)0x060A8BC4, base) < 1) {
        *(volatile u8 *)0x06074438 = 2;
        TRACE_LOG(0x000204FFU);
        FUN_06042e00((void *)0x060A8B64);
        FUN_06042e04();
    }

    chg_scuim = *(void (**)(s32, s32))0x06000344;
    chg_scuim(-260, 0);

    TRACE_LOG(0x00020506U);

    attr_tbl = (s8 *)0x060743D6;
    idx = 0;
    while (attr_tbl[idx] != -1) {
        off = ((u32 *)base)[idx];
        hdr = base + (off & ~3U);
        pal = hdr + 16;

        if (idx == 0) {
            FUN_06007ac8(0, 256, pal);
        } else if (idx == 3) {
            FUN_06007ac8(256, 256, pal);
        } else if (idx == 35) {
            FUN_06007ac8(768, 256, pal);
        }

        pix = pal + ((u32)(*(u16 *)(hdr + 2)) << 1);
        color = (u16)(((((u32)(u8)attr_tbl[idx] & 63U) << 4) & 0x03F0U) | 0x5000U);
        FUN_060af756(idx, 32, color, *(u16 *)(hdr + 4), *(u16 *)(hdr + 6), pix);

        idx++;
        *(volatile u16 *)0x060A1432 = (u16)(*(volatile u16 *)0x060A1432 + 1);
    }

    slot = (u16)(*(volatile u16 *)0x060A1418 & 3U);
    if (slot > 3) {
        slot = 3;
    }
    slot = (u16)(slot + 36);
    off = ((u32 *)base)[slot];
    hdr = base + (off & ~3U);
    pal = hdr + 16;
    pix = pal + ((u32)(*(u16 *)(hdr + 2)) << 1);
    FUN_060af756(idx, 32, 0x5200, *(u16 *)(hdr + 4), *(u16 *)(hdr + 6), pix);
    FUN_06007ac8(512, 256, pal);

    idx++;
    *(volatile s16 *)0x060A49D4 = -192;
    *(volatile s16 *)0x060A49D6 = 16;
    *(volatile s16 *)0x060A49D8 = 16;
    *(volatile s16 *)0x060A49DA = -192;
    *(volatile u16 *)0x060A4B28 = idx;

    off = *(u32 *)(base + 0x00A0);
    hdr = base + (off & ~3U);
    pix = hdr + 16 + ((u32)(*(u16 *)(hdr + 2)) << 1);
    FUN_060af756(idx, 0, 0x5000, *(u16 *)(hdr + 4), *(u16 *)(hdr + 6), pix);

    idx++;
    *(volatile u16 *)0x060A1432 = (u16)(*(volatile u16 *)0x060A1432 + 1);
    *(volatile u16 *)0x060A4B26 = idx;

    off = *(u32 *)(base + 0x00A4);
    hdr = base + (off & ~3U);
    pix = hdr + 16 + ((u32)(*(u16 *)(hdr + 2)) << 1);
    FUN_060af756(idx, 0, 0x5000, *(u16 *)(hdr + 4), *(u16 *)(hdr + 6), pix);

    *(volatile u16 *)0x060A1432 = (u16)(*(volatile u16 *)0x060A1432 + 1);

    TRACE_LOG(0x00020544U);
    *(volatile u16 *)0x06074430 = 0x0545;
    TRACE_LOG(0x00020545U);
    *(volatile u16 *)0x06074430 = 0x0546;
    TRACE_LOG(0x00020546U);
    *(volatile u16 *)0x06074430 = 0x0547;
    TRACE_LOG(0x00020547U);
    *(volatile u16 *)0x06074430 = 0x0548;
    TRACE_LOG(0x00020548U);
}
