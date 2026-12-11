/* ROM 0x060B3B34 */
// @func 0x060B3B34 DECOMPILED
#include "sh2.h"

extern void *FUN_060b7dea(u32, u32, void *);

/* Builds a twelve-word descriptor on the frame (r15+4 .. r15+51) and calls
 * FUN_060b7dea.
 *   r4 is spilled to the frame at +0 and never read back.
 *   r13 = r5, r12 = r6, and r7 is stored as descriptor word 0.
 *   The three stack arguments are read with `mov.l @(72/76/80,r15)` -- the
 *   frame is 56 bytes and four registers were pushed, so those are the fifth,
 *   sixth and seventh arguments -- and become words 1, 8 and 9:
 *     +4  = r7        +8  = arg5      +12 = 0
 *     +16 = 0         +20 = 0         +24 = 1
 *     +28 = 0         +32 = 0         +36 = arg6
 *     +40 = arg7      +44 = 0         +48 = 7
 *   r14 is kept at 0 and used for every constant word.
 *   pool[0x060B3BB8] = 0x060B7DEA
 *   r4 = r13 (= arg2), r5 = r12 (= arg3), r6 = r15+4, so
 *   FUN_060b7dea(arg2, arg3, descriptor), returning its pointer result. */
struct Desc_060b3b34 {
    u32 f0;
    u32 f1;
    u32 f2;
    u32 f3;
    u32 f4;
    u32 f5;
    u32 f6;
    u32 f7;
    u32 f8;
    u32 f9;
    u32 f10;
    u32 f11;
};

void *FUN_060b3b34(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                   u32 arg5, u32 arg6, u32 arg7)
{
    volatile u32 unused = arg1;
    register u32 zero = 0;
    register u32 a2 = arg2;
    register u32 a3 = arg3;
    struct Desc_060b3b34 d;

    d.f0 = arg4;
    d.f1 = arg5;
    d.f2 = zero;
    d.f3 = zero;
    d.f4 = zero;
    d.f5 = 1;
    d.f6 = zero;
    d.f7 = zero;
    d.f8 = arg6;
    d.f9 = arg7;
    d.f10 = zero;
    d.f11 = 7;

    return FUN_060b7dea(a2, a3, &d);
}
