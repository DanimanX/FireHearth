/* ROM 0x060BC6B8 */
// @func 0x060BC6B8 DECOMPILED
#include "sh2.h"

/* Pushes one request record into the driver block pointed to by 0x060C47F8
 * and kicks the scheduler; returns -1 when a request is already pending.
 *
 * Evidence:
 *   pool 0x060BC720 = 0x060C47F8 (HIGH_WORK_RAM) holds the block pointer,
 *   reloaded with `mov.l @r1,r3` before every store.
 *   The pending word is at block+0x030C (inline pool word 0x060BC70E =
 *   0x030C, used with `mov.l @(r0,r3)`); non-zero returns -1 (`mov #-1,r0` in
 *   the rts delay slot).
 *   The record layout is built with `add #4,r0` between stores: +0x030C = 1,
 *   +0x0310 = r4, +0x0314 = r5, +0x0318 = r6, +0x031C = 0 (`mov #0,r2`),
 *   +0x0320 = r7 and +0x0324 = the fifth argument (`mov.l @(8,r15),r2`, the
 *   stack word after the 4-byte frame).
 *   `bsr 0x060BD060` (FUN_060bd060) receives r4 = sp, i.e. a pointer to the
 *   4-byte frame word, and the routine returns 0 (`mov #0,r0` after the
 *   call). */
#define G_060C47F8 (*(u32 *)0x060C47F8)

extern void FUN_060bd060(u8 *buf);

u32 FUN_060bc6b8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u8 buf[4];

    if (*(u32 *)(G_060C47F8 + 0x030C) != 0)
        return 0xFFFFFFFFu;

    *(u32 *)(G_060C47F8 + 0x030C) = 1;
    *(u32 *)(G_060C47F8 + 0x0310) = a;
    *(u32 *)(G_060C47F8 + 0x0314) = b;
    *(u32 *)(G_060C47F8 + 0x0318) = c;
    *(u32 *)(G_060C47F8 + 0x031C) = 0;
    *(u32 *)(G_060C47F8 + 0x0320) = d;
    *(u32 *)(G_060C47F8 + 0x0324) = e;

    FUN_060bd060(buf);
    return 0;
}
