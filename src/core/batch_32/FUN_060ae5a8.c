/* ROM 0x060AE5A8 */
// @func 0x060AE5A8 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 4;
    u32 bit27 : 1;
    u32 pad1  : 27;
} Reg060C3568;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Reg060C354E;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C354E ((volatile Reg060C354E *)0x060C354E)

void FUN_060ae5a8(void)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile Reg060C354E *p = G_060C354E;

    reg->bit27 = 1;
    p->f0 &= 0xFF00;

    reg->bit27 = 1;
    p->f0 &= 0x00FF;

    reg->bit27 = 1;
    p->f2 &= 0xFF00;

    reg->bit27 = 1;
    p->f2 &= 0x00FF;

    reg->bit27 = 1;
    p->f4 = 0;

    reg->bit27 = 1;
    p->f6 &= 0xFF00;

    reg->bit27 = 1;
    p->f6 &= 0x00FF;

    reg->bit27 = 1;
}
