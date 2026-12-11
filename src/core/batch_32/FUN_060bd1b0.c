/* ROM 0x060BD1B0 */
// @func 0x060BD1B0 DECOMPILED
#include "sh2.h"

#define G_060C47F8 (*(u8 **)0x060C47F8)

extern s32 FUN_060bdebc(u32 first, u32 second, u32 third);
extern void FUN_060bd8ba(void);
extern s32 FUN_060b26dc(u32 arg);

u32 FUN_060bd1b0(u32 *param)
{
    u8 *base;
    s32 result;

    base = G_060C47F8;
    if (*(u32 *)(base + 0x0328) == 1) {
        result = FUN_060bdebc(
            *(u32 *)(base + 0x032C),
            *(u32 *)(base + 0x0330),
            *(u32 *)(base + 0x0334)
        );
        if (result != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*param)++;
        *(u32 *)(G_060C47F8 + 0x0328) = 2;
    }

    base = G_060C47F8;
    if (*(u32 *)(base + 0x0328) == 2) {
        result = FUN_060b26dc(0);
        if (result == 0) {
            *(u32 *)(G_060C47F8 + 0x0328) = 0;
            return 0;
        }
    }

    return 1;
}
