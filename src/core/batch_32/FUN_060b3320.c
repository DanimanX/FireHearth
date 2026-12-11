/* ROM 0x060B3320 */
// @func 0x060B3320 DECOMPILED
#include "sh2.h"

extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);

extern u8  FUN_060b391e(void);
extern u16 FUN_060b38d4(s8);

#define G_060C46C0 (*(volatile u8 * volatile *)0x060C46C0)

u32 FUN_060b3320(volatile u8 *srcA, volatile u8 *srcB)
{
    int saved_imask;

    saved_imask = _builtin_get_imask();
    _builtin_set_imask(15);

    if (FUN_060b391e() == 0) {
        _builtin_set_imask(saved_imask);
        return 1;
    }

    G_060C46C0[2] = srcA[0] | srcB[0];
    G_060C46C0[3] = (u8)(((u32)srcB[1] << 5) | FUN_060b38d4((s8)srcB[2]));
    G_060C46C0[4] = (u8)(*(volatile u16 *)(srcA + 2) >> 8);
    G_060C46C0[5] = (u8)(*(volatile u16 *)(srcA + 2));
    G_060C46C0[6] = (u8)(*(volatile u16 *)(srcA + 4) >> 8);
    G_060C46C0[7] = (u8)(*(volatile u16 *)(srcA + 4));
    G_060C46C0[8] = (u8)(*(volatile u16 *)(srcB + 4) >> 8);
    G_060C46C0[9] = (u8)(*(volatile u16 *)(srcB + 4));
    G_060C46C0[10] = (u8)(((u32)srcB[6] << 3) | (u32)srcB[7]);
    G_060C46C0[11] = (u8)(((u32)srcB[8] << 3) | (u32)srcB[9]);
    G_060C46C0[13] = 0;
    *(volatile u16 *)G_060C46C0 = 0x8500;

    _builtin_set_imask(saved_imask);
    return 0;
}
