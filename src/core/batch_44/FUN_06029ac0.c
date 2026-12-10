/* ROM 0x06029AC0 */
// @func 0x06029AC0 DECOMPILED
#include "sh2.h"

extern void FUN_06055f78(void *dst, const void *src, u32 len);
extern void FUN_06029a6a(s32 a, s32 b, s32 c, u8 *buf);
extern void FUN_060abe50(u8 *buf);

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
        FUN_06029a6a(6, 7, 12, buf);
        FUN_06029a6a(6, 6, 13, buf);
    }
    if (mode == 2) {
        FUN_06029a6a(6, 7, 6, buf);
        FUN_06029a6a(6, 6, 2, buf);
    }
    if (mode == 3) {
        FUN_06029a6a(6, 4, 7, buf);
        FUN_06029a6a(6, 0, 3, buf);
    }
    if (mode == 4) {
        FUN_06055f78(buf, (const void *)0x06069BDC, 16);
    }
    if (mode == 5) {
        FUN_06029a6a(6, 6, 2, buf);
        FUN_06029a6a(0, 2, 6, buf);
        FUN_06029a6a(0, 1, 6, buf);
        FUN_06029a6a(2, 2, 6, buf);
        FUN_06029a6a(2, 1, 6, buf);
        FUN_06029a6a(4, 2, 6, buf);
        FUN_06029a6a(4, 1, 6, buf);
    }
    if (mode == 6) {
        FUN_06029a6a(0, 1, 5, buf);
        FUN_06029a6a(0, 0, 5, buf);
        FUN_06029a6a(2, 1, 5, buf);
        FUN_06029a6a(2, 0, 5, buf);
        FUN_06029a6a(4, 1, 5, buf);
        FUN_06029a6a(4, 0, 5, buf);
        FUN_06029a6a(6, 6, 1, buf);
        FUN_06029a6a(6, 5, 1, buf);
        FUN_06029a6a(6, 7, 6, buf);
        FUN_06029a6a(6, 3, 2, buf);
        FUN_06029a6a(6, 1, 15, buf);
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
