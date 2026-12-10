/* ROM 0x0602A810 */
// @func 0x0602A810 DECOMPILED
#include "sh2.h"

#define G_060B1B94 (*(u32 *)0x060B1B94)
#define G_060A1432 (*(u16 *)0x060A1432)
#define G_060A1434 (*(u16 *)0x060A1434)
#define G_060A1436 (*(u16 *)0x060A1436)

extern u32 FUN_060b1b94(u32);

void FUN_0602a810(u16 count, u32 *src, u32 *arg2, u32 *arg3)
{
    u32 mask31 = 31;
    u16 mask13 = G_060A1432;
    u16 mask14 = G_060A1434;
    u32 biosMask = 0x00008000;
    u32 (*callback)(u32) = (u32 (*)(u32))G_060B1B94;
    u32 raw;
    u32 fieldA;
    u32 fieldB;
    u32 fieldC;
    u32 result1;
    u32 result2;
    u32 result3;
    u32 valA;
    u32 valB;
    u32 valC;
    u32 *outPtr;
    u32 outVal;
    u32 outVal2;

    do {
        count--;
        raw = (u32)(u16)src[26];
        fieldA = (raw & mask31) << 16;
        fieldB = ((raw & mask14) << 8) << 1;
        fieldC = ((raw & mask13) << 2) << 2;
        fieldC = fieldC << 2;

        result1 = callback(raw);
        result2 = callback((u32)(s16)(s32)(result1 >> 16));
        result3 = callback(fieldC);
        result3 = (u32)(s32)(result3 >> 11);

        valA = result2;
        valB = result3;

        if ((u32)(u16)valA > mask31) valA = mask31;
        if ((u32)(u16)valB > mask14) valB = mask14;
        if ((u32)(u16)valB > mask13) valB = mask13;

        valA &= mask31;
        valB &= mask14;
        valC = (u32)(s32)result2 >> 6;
        valC &= mask13;

        outPtr = arg2 + 26;
        outVal = (u32)(u16)outPtr[0];
        outVal &= biosMask;
        outVal2 = (u32)(u16)src[28];
        outVal2 &= biosMask;
        outVal |= outVal2;
        outVal |= valA;
        outVal |= valB;
        outVal |= valC;
        outPtr[0] = outVal;

        arg2 += 26;
        arg2[26] += 2;
        src += 28;
        src[28] += 2;
    } while (count >= 0);
}
