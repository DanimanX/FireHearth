/* ROM 0x060BD240 */
// @func 0x060BD240 DECOMPILED
#include "sh2.h"

typedef struct {
    u8  pad0[0x338];
    u32 f338;
    u32 f33C;
    u32 f340;
    u32 f344;
} Ctx_060bd240;

#define HIGH_WORK_RAM (*(Ctx_060bd240 * volatile *)0x060C47F8)

extern s32 FUN_060be4b8(s32 a, u32 b);
extern void FUN_060bd8ba(void);
extern s32 FUN_060bd810(u32 mask);
extern s32 FUN_060bdf14(u32 a, u32 b, u32 c);
extern void FUN_060b7814(u32 mask);

s32 FUN_060bd240(u32 *param)
{
    s32 status = 1;

    if (HIGH_WORK_RAM->f338 == 1) {
        if (HIGH_WORK_RAM->f340 == 0 && HIGH_WORK_RAM->f344 == 0x0000FFFF) {
            if (FUN_060be4b8(0, HIGH_WORK_RAM->f33C) != 0) {
                return 1;
            }
            FUN_060bd8ba();
            (*param)++;
            HIGH_WORK_RAM->f338 = 4;
        } else if (HIGH_WORK_RAM->f344 == 0) {
            status = 0;
        } else {
            HIGH_WORK_RAM->f338 = 2;
        }
    }

    if (HIGH_WORK_RAM->f338 == 2) {
        s32 res = FUN_060bdf14(HIGH_WORK_RAM->f33C, HIGH_WORK_RAM->f340, HIGH_WORK_RAM->f344);
        (*param)++;
        if (res == 0) {
            HIGH_WORK_RAM->f338 = 3;
            FUN_060bd8ba();
        }
    }

    if (HIGH_WORK_RAM->f338 == 3) {
        if (FUN_060bd810(0x80) != 0) {
            status = 0;
        }
    }

    if (HIGH_WORK_RAM->f338 == 4) {
        if (FUN_060bd810(64) != 0) {
            status = 0;
        }
    }

    if (status == 1) {
        return 1;
    }

    FUN_060b7814(0x0000FFF7);
    HIGH_WORK_RAM->f338 = 0;
    return 0;
}
