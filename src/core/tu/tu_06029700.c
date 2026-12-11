/* Translation unit tu_06029700 (0x06029700..0x06029A6A) */
#include "sh2.h"

extern void FUN_060aad90(u32 p);
extern void FUN_060aadb4(u32 p);
extern void FUN_060ab2e8(u8 *p);
extern void FUN_060ab330(u32 mask, u8 *p);

void FUN_06029738(u32 allocType, u8 flags);

/* @func 0x06029700 DECOMPILED */
void FUN_06029700(void)
{
    FUN_060aad90(0x060A14D0u);
    *(u8 *)(0x060A14D0u + 8) = 1;
    *(u8 *)(0x060A14D0u + 9) = 1;
    FUN_060aadb4(0x060A14D0u);

    FUN_06029738(0, 0);
    FUN_06029738(1, 0);
    FUN_06029738(2, 0);
    FUN_06029738(3, 0);
    FUN_06029738(4, 0);
}

/* @func 0x06029738 DECOMPILED */
void FUN_06029738(u32 allocType, u8 flags)
{
    u8 *baseTable = (u8 *)0x060A14E0;
    u8 *tableBase = (u8 *)0x06068B0C;
    u8 *entryTable = (u8 *)0x0606866C;
    u16 *pIndex = (u16 *)0x060BFBCC;
    u32 vramBase = 0x25E00000;
    u8 *pEntry;

    if (allocType == 0) {
        pEntry = baseTable;
        FUN_060ab2e8(pEntry);
        *(u8 *)(pEntry + 0) = flags;
        *(u8 *)(pEntry + 1) = 1;
        *(u8 *)(pEntry + 2) = 1;
        *(u8 *)(pEntry + 8) = 1;
        *(u8 *)(pEntry + 3) = 3;
        *(u8 *)(pEntry + 5) = 1;
        *(u8 *)(pEntry + 6) = 0;
        *(u8 *)(pEntry + 7) = 0;
        *(u32 *)(pEntry + 12) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6));
        *(u32 *)(pEntry + 16) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 4);
        *(u32 *)(pEntry + 20) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 8);
        *(u32 *)(pEntry + 24) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 12);
        *(u16 *)(pEntry + 10) = 0;
        FUN_060ab330(4, pEntry);
    } else if (allocType == 1) {
        pEntry = baseTable + 76;
        FUN_060ab2e8(pEntry);
        *(u8 *)(pEntry + 0) = flags;
        *(u8 *)(pEntry + 1) = 1;
        *(u8 *)(pEntry + 2) = 1;
        *(u8 *)(pEntry + 8) = 1;
        *(u8 *)(pEntry + 3) = 3;
        *(u8 *)(pEntry + 5) = 1;
        *(u8 *)(pEntry + 6) = 0;
        *(u8 *)(pEntry + 7) = 0;
        *(u32 *)(pEntry + 12) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 16);
        *(u32 *)(pEntry + 16) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 20);
        *(u32 *)(pEntry + 20) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 24);
        *(u32 *)(pEntry + 24) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 28);
        *(u16 *)(pEntry + 10) = 0;
        FUN_060ab330(8, pEntry);
    } else if (allocType == 2) {
        pEntry = baseTable + 152;
        FUN_060ab2e8(pEntry);
        *(u8 *)(pEntry + 0) = flags;
        *(u8 *)(pEntry + 1) = 1;
        *(u8 *)(pEntry + 2) = 1;
        *(u8 *)(pEntry + 8) = 1;
        *(u8 *)(pEntry + 3) = 3;
        *(u8 *)(pEntry + 5) = 0;
        *(u8 *)(pEntry + 6) = 0;
        *(u8 *)(pEntry + 7) = 0;
        *(u32 *)(pEntry + 12) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 32);
        *(u32 *)(pEntry + 16) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 36);
        *(u32 *)(pEntry + 20) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 40);
        *(u32 *)(pEntry + 24) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 44);
        *(u16 *)(pEntry + 10) = 0;
        FUN_060ab330(16, pEntry);
    } else if (allocType == 3) {
        pEntry = baseTable + 228;
        FUN_060ab2e8(pEntry);
        *(u8 *)(pEntry + 0) = flags;
        *(u8 *)(pEntry + 1) = 1;
        *(u8 *)(pEntry + 2) = 1;
        *(u8 *)(pEntry + 8) = 1;
        *(u8 *)(pEntry + 3) = 3;
        *(u8 *)(pEntry + 5) = 0;
        *(u8 *)(pEntry + 6) = 0;
        *(u8 *)(pEntry + 7) = 0;
        *(u32 *)(pEntry + 12) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 48);
        *(u32 *)(pEntry + 16) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 52);
        *(u32 *)(pEntry + 20) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 56);
        *(u32 *)(pEntry + 24) = vramBase + *(u32 *)(entryTable + ((s32)*(s8 *)(tableBase + (s16)*pIndex * 52 + 5) << 6) + 60);
        *(u16 *)(pEntry + 10) = 0;
        FUN_060ab330(32, pEntry);
    } else if (allocType == 4) {
        FUN_060ab2e8(baseTable + 304);
    }
}
