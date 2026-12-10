/* ROM 0x0604020A */
// @func 0x0604020A DECOMPILED
#include "sh2.h"

/* Recomputes a span length from three signed halfwords of the object in r4 and
 * tail-calls the consumer with it:
 *   n = s16[p+0x16] + s16[p+0x06] + s16[p+0x1E] - s16[p+0x0A] - 1
 *   if ((s16)n > 0) FUN_06040144(p, n);
 * `add #4,r5` only pre-biases the two offsets read through r5 (4+2=6, 4+6=10).
 * `exts.w r14,r3` / `cmp/pl` truncate *for the test only*: `mov r14,r5` hands
 * the full 32-bit result to the callee.
 * The tail call is `bra 0x06040144` with `mov.l @r15+,r14` in the delay slot;
 * the other exit is `rts` / `mov.l @r15+,r14`, so nothing is returned. */
typedef struct {
    u8 pad00[0x06];
    s16 f06;
    s16 f08;
    s16 f0a;
    u8 pad0c[0x0a];
    s16 f16;
    u8 pad18[0x06];
    s16 f1e;
} Obj0604020a;

extern void FUN_06040144(Obj0604020a *p, s32 n);

void FUN_0604020a(Obj0604020a *p)
{
    s32 n = p->f16 + p->f06 + p->f1e - p->f0a - 1;

    if ((s16)n > 0)
        FUN_06040144(p, n);
}
