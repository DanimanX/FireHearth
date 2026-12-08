/* ROM 0x060052AC */
// @func 0x060052AC DECOMPILED
#include "sh2.h"

/* Releases record `id` of the array whose base is the pool literal at
 * 0x060052FC = 0x060A1368.
 *
 *   mov r4,r3 / mov r4,r14 / shll2 r14 / add r3,r14 / shll2 r14
 *       -> r14 = id * 20   (4*id + id, then *4: the record stride)
 *   exts.b r14,r14          -> only the low byte survives, signed
 *   add r2,r14              -> r14 = 0x060A1368 + (s8)(id * 20)
 *   mov.l @(4,r14),r4 / tst r4,r4 / bt 0x060052CC
 *       -> if (rec->f4 != 0) call it; pool 0x06005304 = 0x06006706
 *   mov #0,r4 then four stores: words +4, +8, +12 and bytes +17, +16
 *       (the `mov #17,r0` / `mov #16,r0` two lines later supply the two
 *        byte offsets).
 * r0 is never written, so the routine is void. */
extern void FUN_06006706(u32 p);

void FUN_060052ac(u32 id)
{
    u32 *rec = (u32 *)(0x060A1368u + (s32)(s8)(id * 20u));

    if (rec[1] != 0)
        FUN_06006706(rec[1]);
    rec[1] = 0;
    rec[2] = 0;
    rec[3] = 0;
    ((vu8 *)rec)[17] = 0;
    ((vu8 *)rec)[16] = 0;
}
