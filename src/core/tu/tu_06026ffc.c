/* Translation unit tu_06026ffc (0x06026FFC..0x06027210, 532 bytes) */
#include "sh2.h"

extern void FUN_06026dac(void *stream, void *buf, s32 size);
extern void FUN_06026eca(void *stream, u32 offset);

#define G_0609C0E0 ((u32 *)0x0609C0E0)
#define G_0609BF78 ((u8 *)0x0609BF78)
#define G_0609C0B0 ((u8 *)0x0609C0B0)

/* ROM 0x06026FFC */
/* @func 0x06026FFC DECOMPILED */
void FUN_06026ffc(s32 index, void *stream)
{
    u32 *hdr;
    u8 *entry;
    u8 *q;
    s32 count;

    FUN_06026dac(stream, (void *)0x0609C0E0, 0x100);
    hdr = G_0609C0E0;

    if (hdr[5] != 0) {
        FUN_06026eca(stream, hdr[4]);

        entry = G_0609BF78 + (s16)(index * 52);
        FUN_06026dac(stream, entry + 0, 2);
        FUN_06026dac(stream, entry + 2, 2);
        FUN_06026dac(stream, entry + 4, 2);
        FUN_06026dac(stream, entry + 6, 2);
        FUN_06026dac(stream, entry + 8, 2);
        FUN_06026dac(stream, entry + 10, 2);
        FUN_06026dac(stream, entry + 12, 2);
        FUN_06026dac(stream, entry + 14, 2);

        if (index != 4) {
            entry = G_0609BF78 + (s16)(index * 52);
            count = (s32)*(s16 *)(entry + 0) * (s32)*(s16 *)(entry + 2);
            FUN_06026dac(stream, entry + 16, count << 1);
        }
    }

    if (hdr[9] != 0) {
        FUN_06026eca(stream, hdr[8]);
        q = G_0609C0B0 + (index << 3);
        FUN_06026dac(stream, q, 4);
        FUN_06026dac(stream, q + 4, 2);
    }
}

/* ROM 0x060270EC */
/* @func 0x060270EC DECOMPILED */
s32 FUN_060270ec(u8 a, u8 b, u8 c, u8 d)
{
    if (d == 0) {
        return 0;
    }

    if (a == 0) {
        if (b == 0) {
            if (c == 0) {
                return 1;
            }
            return 2;
        }
        if (c == 0) {
            return 3;
        }
        return 4;
    }

    if (b == 0) {
        if (c == 0) {
            return 5;
        }
        return 6;
    }
    if (c == 0) {
        return 7;
    }
    return 8;
}

/* ROM 0x06027150 */
/* @func 0x06027150 DECOMPILED */
u32 FUN_06027150(s32 sel, s32 mode, u32 val)
{
    u32 a;
    u32 b;
    u32 c;

    switch (mode) {
    case 0:
        a = 0;
        b = val >> 5;
        c = 0x8000;
        break;
    case 1:
    case 3:
        a = (val >> 15) & 0x1FU;
        b = (val >> 5) & 0x3FFU;
        c = 0x400;
        break;
    case 2:
    case 4:
        a = (val >> 15) & 0x1CU;
        b = (val >> 5) & 0xFFFU;
        c = 0x1000;
        break;
    case 5:
    case 7:
        a = ((val >> 15) & 0x1CU) | ((val >> 5) & 3U);
        b = ((val >> 5) & 0xFFFU) >> 2;
        c = 0x1000;
        break;
    case 6:
    case 8:
        a = ((val >> 15) & 0x10U) | ((val >> 5) & 3U);
        b = ((val >> 5) & 0x3FFCU) >> 2;
        c = 0x4000;
        break;
    default:
        return 0;
    }

    if (sel == 0) {
        return a;
    }
    if (sel == 1) {
        return b;
    }
    return c;
}
