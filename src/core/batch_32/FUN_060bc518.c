/* ROM 0x060BC518 */
// @func 0x060BC518 DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM (*(u32 *)0x060C47F8)

extern u32 FUN_06055cf4(u32 *pEntry, u32 param);
extern void FUN_060bce5c(u32 *pFrame);

/* Registers a 2-byte coordinate pair and a 4-byte value into a work-RAM
   entry table indexed by the first argument. Validates the index and a
   per-entry flag before writing. Returns 0 on success, negative on failure. */
s32 FUN_060bc518(u32 entryIndex, u32 coordX, u32 coordY, u32 unused, u32 value)
{
    u32 *pWorkRam;
    s32 result;
    u32 entryCount;
    u32 entryFlag;
    u32 entryOffset;
    u32 *pEntry;
    u32 *pCoordSlot;

    pWorkRam = (u32 *)HIGH_WORK_RAM;

    entryCount = *(s32 *)&pWorkRam[21];

    entryFlag = *(u32 *)&pWorkRam[22 + entryIndex];
    if (entryFlag != 1) {
        result = -7;
        goto done;
    }

    if (entryCount < 24) {
        result = -8;
        goto done;
    }

    entryFlag = *(u32 *)&pWorkRam[22];
    if (entryFlag == 0) {
        *(u32 *)&pWorkRam[22] = 1;
    }

    entryOffset = (u32)entryIndex * 16;

    pEntry = (u32 *)((u8 *)pWorkRam + 92 + entryOffset);
    pCoordSlot = (u32 *)((u8 *)pEntry + 2);

    *(u8 *)pCoordSlot = (u8)coordX;
    *((u8 *)pCoordSlot + 1) = (u8)coordY;

    FUN_06055cf4(pCoordSlot, 6);

    *(u32 *)((u8 *)pEntry + 8) = value;
    *(u32 *)((u8 *)pEntry + 12) = unused;

    *(u32 *)&pWorkRam[21] = entryCount + 1;

    FUN_060bce5c((u32 *)0);
    result = 0;

done:
    return result;
}
