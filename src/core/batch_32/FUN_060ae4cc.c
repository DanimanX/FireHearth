/* ROM 0x060AE4CC */
// @func 0x060AE4CC DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 3;
    u32 bit28 : 1;
    u32 pad1  : 28;
} Reg060C3568;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Reg060C3546;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3546 ((volatile Reg060C3546 *)0x060C3546)

void FUN_060ae4cc(void)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile Reg060C3546 *p = G_060C3546;

    reg->bit28 = 1;
    p->f0 &= 0xFF00;

    reg->bit28 = 1;
    p->f0 &= 0x00FF;

    reg->bit28 = 1;
    p->f2 &= 0xFF00;

    reg->bit28 = 1;
    p->f2 &= 0x00FF;

    reg->bit28 = 1;
    p->f4 &= 0xFF00;

    reg->bit28 = 1;
    p->f4 &= 0x00FF;

    reg->bit28 = 1;
    p->f6 &= 0xFF00;

    reg->bit28 = 1;
    p->f4 &= 0x00FF;

    reg->bit28 = 1;
}
