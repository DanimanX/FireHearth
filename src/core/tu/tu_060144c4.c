/* Translation unit tu_060144c4 (0x060144C4..0x060152A4, 3552 bytes) */
#include "sh2.h"

extern void FUN_060b1b94(void);

extern u32 mkr_rand_next(void);
#define CALL_060B1B94(a, b, c, d, e) ((s32 (*)(u32, u32, u32, u32, u32))(void *)FUN_060b1b94)(a, b, c, d, e)

#define G_060A1458 (*(s32 *)0x060A1458)
#define G_060A145C (*(s32 *)0x060A145C)

typedef struct Pos {
    u8  pad[8];
    s32 x;      /* +8  */
    s32 y;      /* +12 */
} Pos;

/* @func 0x060144C4 DECOMPILED */
s32 FUN_060144c4(Pos *p)
{
    s32 *cam = (s32 *)0x060A1458;
    s32 dx = p->x - cam[0];
    s32 dy;

    if (dx < 0)
        return 1;
    if (dx > 0x01400000)
        return 1;

    dy = p->y - cam[1];
    if (dy < 0)
        return 1;
    if (dy > 0x00F00000)
        return 1;

    return 0;
}

/* @func 0x06014558 DECOMPILED */
void FUN_06014558(u8 *obj)
{
    s32 *cam;
    u8 *table;
    u8 idx;
    s32 off;
    s16 *entry;
    u32 r;

    cam = (s32 *)0x060A1458;
    table = (u8 *)0x0605D04E;
    idx = obj[4];
    off = (s8)((idx * 4 + idx) * 2);
    entry = (s16 *)(table + off);

    *(s32 *)(obj + 8) = ((s32)entry[1] << 16) + cam[0];
    *(s32 *)(obj + 12) = ((s32)entry[2] << 16) + cam[1];

    switch (entry[0]) {
    case 0:
        r = mkr_rand_next() & 0xFFFF;
        *(s32 *)(obj + 8) += (s32)*(s16 *)(table + off + 6) * (s32)r;
        break;
    case 1:
        r = mkr_rand_next() & 0xFFFF;
        *(s32 *)(obj + 12) += (s32)*(s16 *)(table + off + 8) * (s32)r;
        break;
    case 2:
        if ((mkr_rand_next() & 1) != 0) {
            r = mkr_rand_next() & 0xFFFF;
            *(s32 *)(obj + 12) += (s32)*(s16 *)(table + off + 8) * (s32)r;
        } else {
            r = mkr_rand_next() & 0xFFFF;
            *(s32 *)(obj + 8) += (s32)*(s16 *)(table + off + 6) * (s32)r;
        }
        break;
    }
}

/* @func 0x06014626 MATCHING */
void FUN_06014626(u16 *dst, const u16 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

/* @func 0x06014638 MATCHING */
void FUN_06014638(volatile u16 *dst, const volatile u16 *src)
{
    dst[0] += src[0];
    dst[1] += src[1];
    dst[2] += src[2];
    dst[3] += src[3];
}

/* @func 0x0601525A DECOMPILED */
s32 FUN_0601525a(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 r;

    a1 = a0;
    r = CALL_060B1B94(0x00B60000, a1, a2, a3, a0);

    return (s16)(r >> 16) + 0x4000;
}
