/* ROM 0x060B73A8 */
// @func 0x060B73A8 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_060b61f8(s32 angle);
extern s32 FUN_060b615c(s32 angle);

#define ANGLE_TABLE     ((s32 *)0x060C3514)
#define MODE_FLAG       (*(s32 *)0x060C54D4)
#define TABLE_A         ((s32 *)0x060C34F0)
#define TABLE_B         ((s32 *)0x060C3504)
#define TABLE_C         ((s32 *)0x060C351C)
#define OUT_STRUCT_BASE ((u8 *)0x060C270C)
#define VEC_X           ((s32 *)0x060C46EC)
#define VEC_Z           ((s32 *)0x060C46F4)
#define ANGLE_360       0x01680000

void FUN_060b73a8(s32 delta)
{
    u16 selector;
    s32 *anglePtr;
    s32 *out;

    switch (MODE_FLAG) {
    case 1:
        selector = 0;
        break;
    case 2:
        selector = 1;
        break;
    default:
        return;
    }

    if (TABLE_A[selector] != 0) {
        if (TABLE_B[selector] != 0 || TABLE_C[selector] != 0) {
            ANGLE_TABLE[selector] = 0;
            return;
        }
    }

    ANGLE_TABLE[selector] += delta;
    if (ANGLE_TABLE[selector] >= ANGLE_360) {
        ANGLE_TABLE[selector] -= ANGLE_360;
    }
    if (ANGLE_TABLE[selector] < 0) {
        ANGLE_TABLE[selector] += ANGLE_360;
    }

    out = (s32 *)(OUT_STRUCT_BASE + ((u32)selector << 7));
    anglePtr = &ANGLE_TABLE[selector];

    out[0] = (VEC_X[selector] - FUN_060b1b94(FUN_060b61f8(*anglePtr), VEC_X[selector]))
           - FUN_060b1b94(-FUN_060b615c(*anglePtr), VEC_Z[selector]);
    out[1] = (VEC_Z[selector] - FUN_060b1b94(FUN_060b615c(*anglePtr), VEC_X[selector]))
           - FUN_060b1b94(FUN_060b61f8(*anglePtr), VEC_Z[selector]);
    out[2] = 0;
    out[3] = -FUN_060b615c(*anglePtr);
    out[4] = FUN_060b61f8(*anglePtr);
    out[5] = FUN_060b61f8(*anglePtr);
    out[6] = FUN_060b615c(*anglePtr);
}
