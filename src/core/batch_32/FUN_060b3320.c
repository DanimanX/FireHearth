/* ROM 0x060B3320 */
// @func 0x060B3320 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b391e(void);
extern u32 FUN_060b38d4(u32);

#define G_060B3446 (*(u16 *)0x060B3446)
#define G_060B3448 (*(u32 *)0x060B3448)
#define G_060B344C (*(u32 *)0x060B344C)

u32 FUN_060b3320(u8 *srcA, u8 *srcB)
{
    u32 savedT;
    u32 result;
    u8 *workBuf;
    u32 *biosPtr;
    u32 tmp;
    u32 packed;

    savedT = (G_060B3446 & 0xFFFF) | 0xF0;

    tmp = (srcA[0] & 0xFF) | (srcB[0] & 0xFF);
    workBuf = (u8 *)(G_060B3448 + 2);
    workBuf[0] = (u8)tmp;

    tmp = (srcB[1] & 0xFF) << 5;
    packed = tmp | (FUN_060b38d4(srcB[2] & 0xFF) & 0xFF);
    workBuf = (u8 *)(G_060B3448 + 3);
    workBuf[0] = (u8)packed;

    tmp = (srcA[2] >> 8) & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 4);
    workBuf[0] = (u8)tmp;

    tmp = srcA[2] & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 5);
    workBuf[0] = (u8)tmp;

    tmp = (srcA[4] >> 8) & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 6);
    workBuf[0] = (u8)tmp;

    tmp = srcA[4] & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 7);
    workBuf[0] = (u8)tmp;

    tmp = (srcB[4] >> 8) & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 8);
    workBuf[0] = (u8)tmp;

    tmp = srcB[4] & 0xFF;
    workBuf = (u8 *)(G_060B3448 + 9);
    workBuf[0] = (u8)tmp;

    tmp = ((srcB[6] & 0xFF) << 5) | (srcB[7] & 0xFF);
    workBuf = (u8 *)(G_060B3448 + 10);
    workBuf[0] = (u8)tmp;

    tmp = ((srcB[8] & 0xFF) << 5) | (srcB[9] & 0xFF);
    workBuf = (u8 *)(G_060B3448 + 11);
    workBuf[0] = (u8)tmp;

    workBuf = (u8 *)(G_060B3448 + 13);
    workBuf[0] = 0;

    biosPtr = (u32 *)(G_060B3448 + 13);
    biosPtr[0] = G_060B344C;

    result = 0;
    return result;
}
