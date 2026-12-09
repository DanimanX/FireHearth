/* ROM 0x060BA4DC */
// @func 0x060BA4DC DECOMPILED
#include "sh2.h"

extern s32 FUN_06055fbc(s32, s32);
extern s32 FUN_060b4c60(s32, s32, s32);
extern s32 FUN_06055f78(s32, s32);

#define G_060BA57E (*(s16 *)0x060BA57E)

s32 FUN_060ba4dc(s32 *pDescriptor, s32 param5, s32 param6)
{
    s16 chunkSize;
    s32 *pField0;
    s32 *pField1;
    s32 *pField2;
    s32 result;
    s32 totalSize;
    s32 offset;
    s32 remaining;
    s32 clampedSize;
    s32 srcAddr;
    s32 dstAddr;

    chunkSize = G_060BA57E;
    pField0 = pDescriptor;
    pField1 = &pDescriptor[1];
    pField2 = &pDescriptor[2];
    totalSize = param6;

    if (*pField0 == 0) {
        offset = 0;
        result = FUN_06055fbc(param5, 0);
        goto done;
    }

    offset = *pField2;
    if (offset != -1 && offset < chunkSize) {
        offset = chunkSize;
    }

    result = FUN_060b4c60(*pField0, *pField1, chunkSize);
    if (result == chunkSize) {
        *pField2 = 0;
    } else if (result < 0) {
        goto done;
    }

    remaining = *pField2;
    clampedSize = chunkSize - remaining;
    if ((s32)((u32)clampedSize) >= (u32)totalSize) {
        clampedSize = totalSize;
    }

    srcAddr = *pField1 + remaining;
    dstAddr = srcAddr;
    result = FUN_06055f78(dstAddr, param5);

    dstAddr = dstAddr + clampedSize;
    if ((s32)((u32)clampedSize) >= (u32)totalSize) {
        goto done;
    }

    remaining = totalSize - clampedSize;
    result = FUN_060b4c60(*pField0, *pField1, chunkSize);
    if (result == chunkSize) {
        dstAddr = totalSize;
        result = FUN_06055f78(dstAddr, *pField1);
        result = result + param5;
        *pField2 = totalSize;
    } else if (result < 0) {
        result = -1;
        goto done;
    }

done:
    return result;
}
