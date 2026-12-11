/* ROM 0x060AE664 */
// @func 0x060AE664 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 5;
    u32 bit26 : 1;
    u32 pad1  : 26;
} Reg060C3568;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3556 ((volatile u16 *)0x060C3556)

void FUN_060ae664(void)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile u16 *work = G_060C3556;

    reg->bit26 = 1;
    work[0] &= 0xFFFE;

    reg->bit26 = 1;
    work[0] &= 0xFFFD;

    reg->bit26 = 1;
    work[0] &= 0xFFFB;

    reg->bit26 = 1;
    work[0] &= 0xFFF7;

    reg->bit26 = 1;
    work[0] &= 0xFFEF;

    reg->bit26 = 1;
    work[0] &= 0xFFDF;

    reg->bit26 = 1;
    work[0] &= 0xFFBF;

    reg->bit26 = 1;
    work[1] &= 0xFFFE;

    reg->bit26 = 1;
    work[1] &= 0xFFFD;

    reg->bit26 = 1;
    work[1] &= 0xFFFB;

    reg->bit26 = 1;
    work[1] &= 0xFFF7;

    reg->bit26 = 1;
    work[1] &= 0xFFEF;

    reg->bit26 = 1;
    work[1] &= 0xFFDF;

    reg->bit26 = 1;
    work[1] &= 0xFFBF;

    reg->bit26 = 1;
    work[2] = 0;

    reg->bit26 = 1;
    work[3] = 0;

    reg->bit26 = 1;
    work[4] = 0;

    reg->bit26 = 1;
    work[5] = 0;

    reg->bit26 = 1;
    work[6] = 0;

    reg->bit26 = 1;
    work[7] = 0;

    reg->bit26 = 1;
}
