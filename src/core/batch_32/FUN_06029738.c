/* ROM 0x06029738 */
// @func 0x06029738 DECOMPILED
#include "sh2.h"

#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_06068B0C (*(u32 *)0x06068B0C)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0606866C (*(u32 *)0x0606866C)
#define G_060AB2E8 (*(u32 *)0x060AB2E8)
#define G_0609A44  (*(u16 *)0x06029A44)
#define G_0609A46  (*(u16 *)0x06029A46)
#define G_0609A48  (*(u16 *)0x06029A48)
#define G_060AB330 (*(u32 *)0x060AB330)

extern void FUN_060ab2e8(void);
extern void FUN_060ab330(void);

void FUN_06029738(u32 allocType, u32 *pOutput)
{
    u32 *baseTable;
    u32 *tableBase;
    u32 *entryTable;
    u16 *pIndex;
    u32 entrySize;
    u32 *pEntry;
    u8 typeFlag;
    u8 zeroVal;
    s32 offset;
    s32 entryOffset;
    u32 *pAlloc;
    u32 *pResult;

    baseTable = &G_060A14E0;
    typeFlag = (u8)allocType;
    zeroVal = 0;
    entrySize = 52;
    entryTable = &G_0606866C;
    tableBase = &G_06068B0C;
    pIndex = &G_060BFBCC;
    pAlloc = (u32 *)0x25E00000;

    if (allocType == 0) {
        FUN_060ab2e8();
        pEntry = baseTable;
        pEntry[0] = typeFlag;
        pEntry[1] = 1;
        pEntry[2] = 1;
        pEntry[3] = 3;
        pEntry[5] = 1;
        pEntry[6] = 0;
        pEntry[7] = 0;
        pEntry[8] = 1;

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[12] = (u32)(pAlloc + entryTable[entryOffset >> 2]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[16] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 1]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[20] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 2]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pAlloc = pAlloc + entryTable[(entryOffset >> 2) + 3];
        pEntry[24] = (u32)pAlloc;
        pEntry[10] = 0;
        *pOutput = (u32)pEntry;
        allocType = 4;
    } else if (allocType == 1) {
        FUN_060ab2e8();
        pEntry = baseTable + 76;
        pEntry[0] = typeFlag;
        pEntry[1] = 1;
        pEntry[2] = 1;
        pEntry[3] = 3;
        pEntry[5] = 1;
        pEntry[6] = 0;
        pEntry[7] = 0;
        pEntry[8] = 1;

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[12] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 4]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[16] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 5]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[20] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 6]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pAlloc = pAlloc + entryTable[(entryOffset >> 2) + 7];
        pEntry[24] = (u32)pAlloc;
        pEntry[10] = 0;
        *pOutput = (u32)pEntry;
        allocType = 8;
    } else if (allocType == 2) {
        pEntry = baseTable + G_0609A44;
        FUN_060ab2e8();
        pEntry[0] = typeFlag;
        pEntry[1] = 1;
        pEntry[2] = 1;
        pEntry[3] = 3;
        pEntry[5] = 0;
        pEntry[6] = 0;
        pEntry[7] = 0;
        pEntry[8] = 1;

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[12] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 8]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[16] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 9]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[20] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 10]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pAlloc = pAlloc + entryTable[(entryOffset >> 2) + 11];
        pEntry[24] = (u32)pAlloc;
        pEntry[10] = 0;
        *pOutput = (u32)pEntry;
        allocType = 16;
    } else if (allocType == 3) {
        pEntry = baseTable + G_0609A46;
        FUN_060ab2e8();
        pEntry[0] = typeFlag;
        pEntry[1] = 1;
        pEntry[2] = 1;
        pEntry[3] = 3;
        pEntry[5] = 0;
        pEntry[6] = 0;
        pEntry[7] = 0;
        pEntry[8] = 1;

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[12] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 12]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[16] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 13]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pEntry[20] = (u32)(pAlloc + entryTable[(entryOffset >> 2) + 14]);

        offset = (s32)(*pIndex) * (s32)entrySize;
        entryOffset = (s32)(*(s16 *)(tableBase + offset)) << 6;
        pAlloc = pAlloc + entryTable[(entryOffset >> 2) + 15];
        pEntry[24] = (u32)pAlloc;
        pEntry[10] = 0;
        *pOutput = (u32)pEntry;
        allocType = 32;
    } else if (allocType == 4) {
        pEntry = baseTable + G_0609A48;
        FUN_060ab2e8();
    }

    FUN_060ab330();
}
