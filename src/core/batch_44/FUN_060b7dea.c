/* ROM 0x060B7DEA */
// @func 0x060B7DEA DECOMPILED
#include "sh2.h"

extern void FUN_060b7c68(s16 err_code);

#define G_VER_STR_A ((const s8 *)0x060C554C)
#define G_VER_STR_B ((const s8 *)0x060C58D4)
#define G_BIT_TBL   ((const u32 *)0x060C567C)
#define G_USED_MASK (*(volatile u32 *)0x060C556C)
#define G_DEF_0     (*(volatile u32 *)0x060C5910)
#define G_DEF_1     (*(volatile u32 *)0x060C5918)
#define G_HANDLES   ((u8 * volatile *)0x060C4758)

#define ST_U32(st, off) (*(volatile u32 *)((st) + (off)))

static s32 local_strcmp(const s8 *a, const s8 *b)
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return (s32)*a - (s32)*b;
}

void *FUN_060b7dea(u8 *work, u32 unused_arg, const u32 *para)
{
    u8 *st;
    u32 i;
    u32 *dst;
    u32 hdr_sz;

    (void)unused_arg;
    st = work + 52;

    if (local_strcmp(G_VER_STR_A, G_VER_STR_B) != 0) {
        FUN_060b7c68(0x0103);
        return (void *)0;
    }

    for (i = 0; i < 32; i++) {
        if ((G_USED_MASK & G_BIT_TBL[i]) == 0) {
            break;
        }
    }

    if (i == 32) {
        FUN_060b7c68(0x0101);
        return (void *)0;
    }

    dst = (u32 *)work;
    for (hdr_sz = 0; hdr_sz < 13; hdr_sz++) {
        dst[hdr_sz] = para[hdr_sz];
    }

    *(volatile u32 *)(work + 0x140) = para[0];
    ST_U32(st, 0x00) = G_DEF_0;
    ST_U32(st, 0xEC) = G_DEF_1;
    ST_U32(st, 0x04) = 0;
    ST_U32(st, 0x48) = 0;
    ST_U32(st, 0x4C) = 0;
    ST_U32(st, 0x50) = para[0];
    ST_U32(st, 0x54) = para[0];

    hdr_sz = (para[1] & 0x07FFU) + 0x0000B000U;
    ST_U32(st, 0x68) = hdr_sz;
    if (para[1] <= hdr_sz + 0x0800U) {
        FUN_060b7c68(0x0102);
        return (void *)0;
    }

    ST_U32(st, 0x64) = para[1] - ST_U32(st, 0x68);
    ST_U32(st, 0x58) = para[0];
    ST_U32(st, 0x5C) = ST_U32(st, 0x58) + ST_U32(st, 0x64);

    ST_U32(st, 0x08) = 0;
    ST_U32(st, 0x0C) = 0;
    ST_U32(st, 0x10) = 0;
    ST_U32(st, 0xF0) = 0;
    ST_U32(st, 0xF4) = 0;
    ST_U32(st, 0xF8) = 0;
    ST_U32(st, 0xFC) = 0;
    ST_U32(st, 0x100) = 0;
    ST_U32(st, 0x104) = 0;
    ST_U32(st, 0x108) = 0;
    ST_U32(st, 0x18) = 0;
    ST_U32(st, 0x1C) = 0;
    ST_U32(st, 0x20) = 0;
    ST_U32(st, 0x34) = 0;
    ST_U32(st, 0x38) = 0;
    ST_U32(st, 0x3C) = 0;
    ST_U32(st, 0xE8) = 0;
    ST_U32(st, 0x9C) = 1;
    ST_U32(st, 0xA0) = 0;
    ST_U32(st, 0x44) = 21;
    ST_U32(st, 0x78) = para[8];
    ST_U32(st, 0x80) = 0;
    ST_U32(st, 0x84) = 0;
    ST_U32(st, 0x88) = 0;
    ST_U32(st, 0x8C) = 0;
    ST_U32(st, 0x90) = 0;
    ST_U32(st, 0x40) = 0;

    G_USED_MASK |= G_BIT_TBL[i];
    G_HANDLES[i] = work;
    return (void *)&G_HANDLES[i];
}
