/* ROM 0x060152A4 */
// @func 0x060152A4 DECOMPILED
#include "sh2.h"

/* FUN_06007fa2(a, 4) allocates the object; `b` is spilled to the stack
 * across the call (`mov.l r5,@r15`) and its low 16 bits are read back via
 * `mov.w @(2,r15),r0`. */
typedef struct {
    u32 f00;
    u8 pad04[16];
    u16 f14;
    u16 f16;
    u8 pad18[40];
    u32 f40;
    u32 f44;
    u8 pad48[10];
    s16 f52;
    u8 pad54[48];
    u16 f84;
    u8 f86;
    u8 f87;
    u8 pad88[56];
    u32 fC0;
} Obj_060152a4;

typedef struct {
    u16 f00;
    u16 pad02;
    u32 f04;
    u32 f08;
    u16 f0C;
    u16 pad0E;
    u8 f10;
} Rec_060152a4;

extern Obj_060152a4 *FUN_06007fa2(u32 a, s32 b);
extern Rec_060152a4 *FUN_060091a2(s32 a);

/* Builds an effect object from a 0xF1 descriptor. */
void FUN_060152a4(u32 a, u32 b)
{
    Obj_060152a4 *p;
    Rec_060152a4 *q;

    p = FUN_06007fa2(a, 4);
    p->f00 = 0x060152FA;
    q = FUN_060091a2(0xF1);
    p->f14 = q->f00;
    p->f16 = (u16)b;
    p->f44 = q->f08;
    p->f40 = q->f04;
    p->f52 = -3;
    p->f84 = q->f0C;
    p->f86 = p->f87 = q->f10;
    p->fC0 = (u32)q;
}
