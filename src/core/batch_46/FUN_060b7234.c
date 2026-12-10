/* ROM 0x060B7234 */
// @func 0x060B7234 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b615c(s32 angle);
extern s32 FUN_060b61f8(s32 angle);
extern s32 FUN_060b1b94(s32 a, s32 b);

#define G_060C54D4 (*(volatile s32 *)0x060C54D4)

void FUN_060b7234(s32 angle)
{
    s32 slot;
    s32 s;
    s32 c;
    s32 *mat;
    u8 *dst;
    s32 m0, m1, m3, m4, m6, m7;
    s32 mode;

    mode = G_060C54D4;
    if (mode == 1) {
        slot = 0;
    } else if (mode == 2) {
        slot = 1;
    } else {
        return;
    }

    s = FUN_060b615c(angle);
    c = FUN_060b61f8(angle);

    mat = (s32 *)(0x060C46FC + (s32)(s8)((s8)slot * 36));
    m0 = mat[0];
    m1 = mat[1];
    m3 = mat[3];
    m4 = mat[4];
    m6 = mat[6];
    m7 = mat[7];

    mat[0] = FUN_060b1b94(m0, c) + FUN_060b1b94(m1, s);
    mat[1] = -FUN_060b1b94(m0, s) + FUN_060b1b94(m1, c);

    mat[3] = FUN_060b1b94(m3, c) + FUN_060b1b94(m4, s);
    mat[4] = -FUN_060b1b94(m3, s) + FUN_060b1b94(m4, c);

    mat[6] = FUN_060b1b94(m6, c) + FUN_060b1b94(m7, s);
    mat[7] = -FUN_060b1b94(m6, s) + FUN_060b1b94(m7, c);

    dst = (u8 *)(0x060C270C + ((u32)(u16)slot << 7));
    *(s32 *)(dst + 28) = mat[0];
    *(s32 *)(dst + 32) = mat[1];
    *(s32 *)(dst + 40) = mat[3];
    *(s32 *)(dst + 44) = mat[4];
}
