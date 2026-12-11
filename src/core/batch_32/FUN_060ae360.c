/* ROM 0x060AE360 */
// @func 0x060AE360 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 1;
    u32 bit30 : 1;
    u32 pad1  : 30;
} Reg060C3568;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Reg060C3538;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3538 ((volatile Reg060C3538 *)0x060C3538)

void FUN_060ae360(void)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile Reg060C3538 *p = G_060C3538;

    reg->bit30 = 1;
    p->f0 &= 0xFFF0;

    reg->bit30 = 1;
    p->f0 &= 0xF0FF;

    reg->bit30 = 1;
    p->f2 &= 0xFFF0;

    reg->bit30 = 1;
    p->f2 &= 0xF0FF;

    reg->bit30 = 1;
    p->f4 &= 0xFFF0;

    reg->bit30 = 1;
    p->f4 &= 0xF0FF;

    reg->bit30 = 1;
    p->f6 &= 0xFFF0;

    reg->bit30 = 1;
    p->f6 &= 0xF0FF;

    reg->bit30 = 1;
}
