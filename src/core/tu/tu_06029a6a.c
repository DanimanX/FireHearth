/* Translation unit tu_06029a6a (0x06029A6A..0x06029DA8) */
#include "sh2.h"

extern void FUN_06055f78(void *dst, const void *src, u32 len);
extern void FUN_060abe50(u8 *buf);

/* @func 0x06029A6A DECOMPILED */
void FUN_06029a6a(s16 a, s16 b, u16 c, u16 *p)
{
    union {
        u32 w[2];
        u16 h[4];
    } tmp;
    u16 *dst;
    u16 mask;
    u32 shift;

    tmp.w[0] = *(u32 *)0x060A7DB4;
    tmp.w[1] = *(u32 *)0x060A7DB8;

    dst = (u16 *)((u8 *)p + (s32)(a + (b > 3 ? 0 : 1)) * 2);

    mask = tmp.h[b & 3];
    shift = (u32)(b & 3) * 4;

    *dst = (u16)((*dst & mask) | (u16)((u32)c << shift));
}

/* @func 0x06029AC0 DECOMPILED */
void FUN_06029ac0(s16 mode, ...)
{
    u8 buf[16];
    volatile u32 ap_addr;
    s32 arg1;

    ap_addr = (u32)&mode + sizeof(s16);
    if ((ap_addr & 3U) != 0) {
        ap_addr += 2;
    }
    arg1 = *(s32 *)ap_addr;

    FUN_06055f78(buf, (const void *)0x06069BBC, 16);

    if (arg1 == 0) {
        FUN_06055f78(buf, (const void *)0x06069BCC, 16);
    }
    if (arg1 == 1) {
        FUN_06029a6a(6, 7, 12, (u16 *)buf);
        FUN_06029a6a(6, 6, 13, (u16 *)buf);
    }
    if (mode == 2) {
        FUN_06029a6a(6, 7, 6, (u16 *)buf);
        FUN_06029a6a(6, 6, 2, (u16 *)buf);
    }
    if (mode == 3) {
        FUN_06029a6a(6, 4, 7, (u16 *)buf);
        FUN_06029a6a(6, 0, 3, (u16 *)buf);
    }
    if (mode == 4) {
        FUN_06055f78(buf, (const void *)0x06069BDC, 16);
    }
    if (mode == 5) {
        FUN_06029a6a(6, 6, 2, (u16 *)buf);
        FUN_06029a6a(0, 2, 6, (u16 *)buf);
        FUN_06029a6a(0, 1, 6, (u16 *)buf);
        FUN_06029a6a(2, 2, 6, (u16 *)buf);
        FUN_06029a6a(2, 1, 6, (u16 *)buf);
        FUN_06029a6a(4, 2, 6, (u16 *)buf);
        FUN_06029a6a(4, 1, 6, (u16 *)buf);
    }
    if (mode == 6) {
        FUN_06029a6a(0, 1, 5, (u16 *)buf);
        FUN_06029a6a(0, 0, 5, (u16 *)buf);
        FUN_06029a6a(2, 1, 5, (u16 *)buf);
        FUN_06029a6a(2, 0, 5, (u16 *)buf);
        FUN_06029a6a(4, 1, 5, (u16 *)buf);
        FUN_06029a6a(4, 0, 5, (u16 *)buf);
        FUN_06029a6a(6, 6, 1, (u16 *)buf);
        FUN_06029a6a(6, 5, 1, (u16 *)buf);
        FUN_06029a6a(6, 7, 6, (u16 *)buf);
        FUN_06029a6a(6, 3, 2, (u16 *)buf);
        FUN_06029a6a(6, 1, 15, (u16 *)buf);
    }
    if (mode == 7) {
        FUN_06055f78(buf, (const void *)0x06069BEC, 16);
    }
    if (mode == 8) {
        FUN_06055f78(buf, (const void *)0x06069BFC, 16);
    }
    if (mode == 9) {
        FUN_06055f78(buf, (const void *)0x06069C0C, 16);
    }
    if (mode == 10) {
        FUN_06055f78(buf, (const void *)0x06069C1C, 16);
    }
    if (mode == 11) {
        FUN_06055f78(buf, (const void *)0x06069C2C, 16);
    }
    if (mode == 12) {
        FUN_06055f78(buf, (const void *)0x06069C3C, 16);
    }
    if (mode == 13) {
        FUN_06055f78(buf, (const void *)0x06069C4C, 16);
    }
    if (mode == 14) {
        FUN_06055f78(buf, (const void *)0x06069C5C, 16);
    }
    if (mode == 15) {
        FUN_06055f78(buf, (const void *)0x06069C6C, 16);
    }
    if (mode == 16) {
        FUN_06055f78(buf, (const void *)0x06069C7C, 16);
    }
    if (mode == 17) {
        FUN_06055f78(buf, (const void *)0x06069C8C, 16);
    }

    FUN_060abe50(buf);
}

/* @func 0x06029D1A DECOMPILED */
void FUN_06029d1a(u32 index, s32 count, const u16 *src)
{
    u16 *dst = (u16 *)(0x0608F0A8 + index * 2);

    while (count != 0) {
        if ((*dst & 0x8000) != 0) {
            if (*src != 0)
                *dst = *src;
        } else if (index >= 0x0200) {
            *dst = *src;
        }
        dst++;
        src++;
        count--;
    }

    *(u16 *)0x0608F0A6 = 1;
}
