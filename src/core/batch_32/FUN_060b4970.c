/* ROM 0x060B4970 */
// @func 0x060B4970 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b553a(s32 errorCode);
extern u32 FUN_060b4ae8(u32 *base, u32 index);

#define G_060C46C8 (*(u32 *)0x060C46C8)

/* Processes a command from a command structure.
   commandType selects the processing path:
     0 - invoke callback at offset 12 with the command pointer
     1 - skip callback, use saved value directly
     2 - error path (calls FUN_060b553a with -13)
   On success, invokes the callback at offset 8 with the computed size
   and returns its result after resetting state via FUN_060b553a(0). */
s32 FUN_060b4970(s32 commandType, u32 *commandStruct)
{
    s32 accumulatedSize;
    s32 result;
    u32 *workBase;
    u32 *entryBase;
    u32 *callbackPtr = commandStruct;
    u32 elementSize;
    u32 localSlot = 0;
    u32 *commandData = commandStruct;

    if (commandType < 0) {
        accumulatedSize = 0;
        goto validate_size;
    }

    accumulatedSize = 0;
    workBase = &G_060C46C8;
    entryBase = workBase + 1;
    commandData = commandStruct + 3;
    elementSize = commandData[7];
    elementSize = elementSize << 4;
    callbackPtr = entryBase + elementSize;

    FUN_060b4ae8(workBase, 0);

    if (commandType == 1) {
        accumulatedSize += callbackPtr[3];
    } else if (commandType == 2) {
        accumulatedSize += localSlot;
    } else {
        return FUN_060b553a(-13);
    }

validate_size:
    if (accumulatedSize < 0) {
        return FUN_060b553a(-12);
    }
    if ((s32)localSlot < accumulatedSize) {
        return FUN_060b553a(-12);
    }

    result = ((u32 (*)(u32 *, s32))callbackPtr[2])(commandData, accumulatedSize);
    localSlot = result;
    FUN_060b553a(0);
    return localSlot;
}
