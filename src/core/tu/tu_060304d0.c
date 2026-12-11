/* Translation unit tu_060304d0 (0x060304D0..0x06030744, 628 bytes) */
#include "sh2.h"

extern u32 FUN_06006830(u32 path);
extern void FUN_06006952(u32 fp, u32 dst, u32 len);
extern void FUN_060af756(s16 id, s32 a1, s32 mode, s16 w, s16 h, s32 a5);
extern s32 FUN_060afa2c(s16 id);
extern void FUN_06055f78(u32 dst, u32 src, u32 len);
extern void FUN_06007ae8(s32 offset, s32 count, u16 *pal);
extern void FUN_06006938(u32 fp);

extern void FUN_06030744(s16 a, s16 b);
extern void FUN_060307aa(s16 a, s16 b);
extern void FUN_060308a6(s16 a, s16 b);
extern s32 FUN_06030eda(void);
extern s32 FUN_06030fbe(void);

/* @func 0x060304D0 DECOMPILED */
void FUN_060304d0(void)
{
    u32 fp;
    u16 pal[16];
    u8 hdr[16];
    u32 dst_pal;
    u16 idx;
    s8 entry;
    s32 mode;
    u16 vram_off;
    s32 i;

    fp = FUN_06006830(0x060A8AAC);
    *(s16 *)0x060A48EC = *(s16 *)0x060A1432;
    dst_pal = 0x060A493C;
    idx = 0;

    while (*(s8 *)(0x0606C8C0 + (u32)idx) != -1) {
        FUN_06006952(fp, (u32)hdr, 16);
        FUN_06006952(fp, (u32)pal, 32);

        entry = *(s8 *)(0x0606C8C0 + (u32)idx);
        mode = ((((s32)entry & 63) << 4) & 0x03F0) | 0x5000;
        FUN_060af756((s16)(*(s16 *)0x060A48EC + (s16)idx), 0, mode,
                     *(s16 *)(hdr + 4), *(s16 *)(hdr + 6), 0);

        vram_off = (u16)FUN_060afa2c((s16)(*(s16 *)0x060A48EC + (s16)idx));
        FUN_06006952(fp, 0x25C00000 + ((u32)vram_off << 3), *(u32 *)(hdr + 12));

        entry = *(s8 *)(0x0606C8C0 + (u32)idx);
        if (entry < 0 && (entry & 64) != 0) {
            FUN_06055f78(dst_pal, (u32)pal, 32);
            dst_pal += 32;
        } else if (entry > 0) {
            for (i = 0; i < 16; i++) {
                if (pal[i] == 0x7FFF) {
                    pal[i] = 0xFFFF;
                }
            }
            FUN_06007ae8((s32)entry << 4, 16, pal);
        }

        idx = (u16)(idx + 1);
        *(s16 *)0x060A1432 = (s16)(*(s16 *)0x060A1432 + 1);
    }

    *(u16 *)0x060A48EE = idx;
    FUN_06006938(fp);

    *(s16 *)(0x060A48D2 + 4) = *(s16 *)(0x060A48C4 + 4);
    *(s16 *)(0x060A48D2 + 6) = *(s16 *)(0x060A48C4 + 6);
    *(s16 *)(0x060A48D2 + 8) = *(s16 *)(0x060A48C4 + 8);
    *(s16 *)(0x060A48D2 + 10) = *(s16 *)(0x060A48C4 + 10);
    *(s16 *)(0x060A48D2 + 0) = -1;

    if (*(u32 *)0x060A4928 == 0) {
        *(s16 *)(0x060A48E4 + 0) = 8;
        *(s16 *)(0x060A48E4 + 2) = 0;
        *(s16 *)(0x060A48E0 + 0) = 64;
        *(s16 *)(0x060A48E0 + 2) = 36;
        *(s16 *)(0x060A48E8 + 0) = 256;
        *(s16 *)(0x060A48E8 + 2) = 20;
    }
}

/* @func 0x060306A2 DECOMPILED */
void FUN_060306a2(void)
{
    s16 *state = (s16 *)0x060A49AC;

    if (*(s16 *)0x060BFBCC == 0) {
        return;
    }

    switch (*state) {
    case 0:
        FUN_06030744(*(s16 *)0x060A48E4, *(s16 *)0x060A48E6);
        FUN_060307aa(*(s16 *)0x060A48E0, *(s16 *)0x060A48E2);
        FUN_060308a6(*(s16 *)0x060A48E8, *(s16 *)0x060A48EA);
        break;
    case 1:
        if (FUN_06030eda() != 0) {
            *state = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (FUN_06030fbe() != 0) {
            *state = 0;
        }
        break;
    }
}
