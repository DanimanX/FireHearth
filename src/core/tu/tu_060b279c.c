/* Translation unit tu_060b279c (0x060B279C..0x060B2892) */
#include "sh2.h"

typedef struct { u8 b[3]; } blk3_t;

extern void FUN_060b7a48(u8 *dst);
extern void FUN_060b7a5e(u32 a0, u8 *dst);

void FUN_060b27da(const u8 *src, u8 *dst);

/* @func 0x060B279C DECOMPILED */
void FUN_060b279c(const u8 *p)
{
    u8 block[8];

    FUN_060b7a48(block);
    block[0] = 16;
    FUN_060b27da(p, block + 1);
    block[4] = p[16];
    FUN_060b27da(p + 8, block + 5);
    FUN_060b7a5e(0, block);
}

/* @func 0x060B27DA DECOMPILED */
void FUN_060b27da(const u8 *src, u8 *dst)
{
    const u8 *p;

    switch (*(const u32 *)src) {
    case 1:
        p = src + 4;
        dst[0] = (u8)(p[1] | 0x80);
        dst[1] = p[2];
        dst[2] = p[3];
        break;
    case 2:
        dst[0] = 0;
        dst[1] = src[4];
        dst[2] = src[5];
        break;
    case 3:
        *(blk3_t *)dst = *(const blk3_t *)0x060C58BF;
        break;
    case 0:
    default:
        *(blk3_t *)dst = *(const blk3_t *)0x060C58BC;
        break;
    }
}

/* @func 0x060B285A DECOMPILED */
void FUN_060b285a(u32 value)
{
    u8 block[8];

    FUN_060b7a48(block);
    block[0] = 17;
    FUN_060b27da((const u8 *)value, block + 1);
    FUN_060b7a5e(0, block);
}
