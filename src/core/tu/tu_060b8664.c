/* Translation unit tu_060b8664 (0x060B8664..0x060B8934) */
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif

extern s32  FUN_060b7c68(s32);
extern s32  mkr_strncmp(const char *, const char *, s32);
extern s32  FUN_060b8586(u8 **, s32);
extern void FUN_060bf65c(u8 **);
extern void FUN_060b99d4(u8 **);

#define VDP2_TVSTAT_UNCACHED (*(volatile u16 *)0x25F80004)
#define SYS_CLOCK_MODE       (*(u32 *)0x06000324)
#define VBL_COUNTER          (*(s32 *)0x060C4754)
#define FILM_MAGIC_STR       ((const char *)0x060C5920)

/* ROM 0x060B8664 */
// @func 0x060B8664 DECOMPILED
s32 FUN_060b8664(u8 **hn)
{
    u8 *base = *hn;
    u8 *st = base + 52;
    u8 *hdr = *(u8 **)(base + 320);
    s32 i;
    s32 max_sz;
    s32 min_req;

    if (*(u32 *)(st + 72) < 8) {
        return -1;
    }

    if (mkr_strncmp(*(const char **)base, FILM_MAGIC_STR, 4) != 0) {
        FUN_060b7c68(771);
        return -1;
    }

    *(s32 *)(st + 20) = *(s32 *)(hdr + 4);
    if (*(u32 *)(st + 20) > *(u32 *)(st + 100)) {
        FUN_060b7c68(770);
        return -1;
    }

    if (*(u32 *)(st + 72) < *(u32 *)(st + 20)) {
        return -1;
    }

    *(s32 *)(st + 96) = (*(s32 *)(st + 20) + 2047) & -2048;

    if (hdr[37] == 0) {
        *(s32 *)(st + 108) = 0;
    } else {
        *(s32 *)(st + 108) = *(s32 *)(base + 20);
    }

    *(s32 *)(st + 44) = 1;
    *(s32 *)(st + 48) = 1;

    for (i = 0; (u32)i < *(u32 *)(hdr + 60); i++) {
        if (*(s32 *)(hdr + 64 + i * 16 + 8) == -1 && *(s32 *)(st + 108) != 0) {
            *(s32 *)(st + 48) = 0;
        }
        if (*(s32 *)(hdr + 64 + i * 16 + 8) != -1) {
            *(s32 *)(st + 44) = 0;
        }
    }

    max_sz = 0;
    for (i = 1; (u32)i < *(u32 *)(hdr + 60); i++) {
        s32 sz = *(s32 *)(hdr + 64 + i * 16 + 4);
        if (max_sz < sz) {
            max_sz = sz;
        }
    }

    if (*(u32 *)(st + 104) < (u32)max_sz) {
        FUN_060b7c68(769);
        return -1;
    }

    *(s32 *)(st + 104) -= (*(s32 *)(st + 104) - max_sz) & -2048;

    min_req = *(s32 *)(hdr + 68);
    if (min_req <= max_sz) {
        min_req = max_sz;
    }
    if (*(u32 *)(base + 4) < (u32)(*(s32 *)(st + 104) + *(s32 *)(st + 96) + min_req)) {
        FUN_060b7c68(770);
        return -1;
    }

    *(s32 *)(st + 100) = *(s32 *)(base + 4) - *(s32 *)(st + 104) - *(s32 *)(st + 96);
    *(s32 *)(st + 88) = *(s32 *)base + *(s32 *)(st + 96);
    *(s32 *)(st + 92) = *(s32 *)(st + 88) + *(s32 *)(st + 100);

    if (*(s32 *)(st + 52) == 0) {
        s32 v = hdr[36];
        *(s32 *)(st + 52) = v;
        FUN_060b8586(hn, v);
    }

    *(u32 *)(st + 124) = (*(u32 *)(hdr + 40) >> 16) & 0xFFFF;

    if (hdr[38] == 8) {
        *(s32 *)(st + 112) = *(s32 *)(base + 36);
    } else {
        *(s32 *)(st + 112) = *(s32 *)(base + 36) << 1;
    }

    *(u32 *)(st + 116) = ((*(u32 *)(st + 112) >> 1) << 1) + *(u32 *)(base + 32);
    *(s32 *)(st + 76) += *(s32 *)(st + 20);
    *(s32 *)(st + 84) += *(s32 *)(st + 20);
    *(s32 *)(st + 4) = 3;

    return 0;
}

/* ROM 0x060B886E */
// @func 0x060B886E DECOMPILED
void FUN_060b886e(u8 **hn)
{
    u8 *base = *hn;
    u8 *st = base + 52;

    if (*(u32 *)(st + 72) >= *(u32 *)(base + 8)) {
        int imask = get_imask();
        s32 denom;
        set_imask(15);

        if (VDP2_TVSTAT_UNCACHED & 1) {
            if (SYS_CLOCK_MODE != 0) {
                denom = 0x01B1EBFC;
            } else {
                denom = 0x0197380C;
            }
        } else {
            if (SYS_CLOCK_MODE != 0) {
                denom = 0x01B4F4F0;
            } else {
                denom = 0x019A10F4;
            }
        }

        *(s32 *)(st + 152) = ((denom >> 14) + 1) >> 1;
        FUN_060bf65c(hn);
        FUN_060b99d4(hn);
        *(s32 *)(st + 4) = 4;
        *(s32 *)(st + 128) = 0;
        *(s32 *)(st + 224) = VBL_COUNTER;
        set_imask(imask);
    }
}
