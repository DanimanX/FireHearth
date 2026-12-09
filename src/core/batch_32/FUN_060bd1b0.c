/* ROM 0x060BD1B0 */
// @func 0x060BD1B0 DECOMPILED
#include "sh2.h"

#define G_060BD230 (*(u16 *)0x060BD230)
#define G_060BD232 (*(u16 *)0x060BD232)
#define G_060BD234 (*(u32 *)0x060BD234)
#define G_060BD238 (*(u32 *)0x060BD238)
#define G_060BD23C (*(u32 *)0x060BD23C)

extern u32 FUN_060bdebc(u32 *p0, u32 *p1, u32 *p2);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060b26dc(u32 arg);

u32 FUN_060bd1b0(u32 *param)
{
    u32 *highWorkRam;
    u32 *statePtr;
    u32 result;

    highWorkRam = (u32 *)G_060BD234;
    statePtr = (u32 *)((u8 *)highWorkRam + G_060BD230);

    if (*statePtr == 1) {
        result = FUN_060bdebc(
            (u32 *)((u8 *)highWorkRam + G_060BD232 - 4),
            (u32 *)((u8 *)highWorkRam + G_060BD232 - 8),
            (u32 *)((u8 *)highWorkRam + G_060BD232 - 12)
        );
        if (result != 0)
            return 1;

        FUN_060bd8ba();

        (*param)++;
        *(u32 *)((u8 *)highWorkRam + G_060BD230) = 2;
    }

    statePtr = (u32 *)((u8 *)highWorkRam + G_060BD230);
    if (*statePtr == 2) {
        result = FUN_060b26dc(0);
        if (result != 0) {
            *(u32 *)((u8 *)highWorkRam + G_060BD230) = 0;
            return 0;
        }
    }

    return 1;
}
