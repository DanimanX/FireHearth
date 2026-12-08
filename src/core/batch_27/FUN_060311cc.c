/* ROM 0x060311CC */
// @func 0x060311cc DECOMPILED
#include "sh2.h"

/* Builds a 28-byte frame, keeps the argument in [r15] and the output area
 * in [r15+4..r15+27], then calls slot 3 of the vtable at *(0x06000354):
 *
 *   method(r4 = *(u32 *)0x060A49BC, r5 = arg, r6 = &frame[1])
 *
 * If the call returns non-zero the result is handed to FUN_060315e0(r0, 0)
 * and that call's return value is passed through.  If it returns zero, the
 * word at frame offset 24 (`mov.l @(24,r15),r0`, i.e. the last slot the
 * callee could fill) is returned instead. */
extern u32 FUN_060315e0(u32 a, u32 b);

u32 FUN_060311cc(u32 arg)
{
    u32 frame[7];
    u32 vt;
    u32 r;

    frame[0] = arg;
    vt = *(volatile u32 *)0x06000354;
    r = ((u32 (*)(u32, u32, void *))(*(volatile u32 *)(vt + 12)))
            (*(volatile u32 *)0x060A49BC, arg, &frame[1]);

    if (r != 0)
        return FUN_060315e0(r, 0);
    return frame[6];
}
