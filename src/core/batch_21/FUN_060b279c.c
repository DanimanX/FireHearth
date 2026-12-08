/* ROM 0x060B279C */
// @func 0x060B279C DECOMPILED
#include "sh2.h"

/* Formats the 8-byte payload at r4+0 and r4+8 into a 12-byte local block and
 * submits it.
 *
 *   add #-8,r15 (frame, but 12 bytes are addressed: the compiler folded the
 *   block base) / pool 0x060B282C = 0x060B7A48 -> FUN_0600B7A48(&block[4])
 *   (`jsr` delay `mov r15,r4`; that helper copies 8 bytes from 0x060C58CC
 *   into the buffer: r0 = 8, r1 = destination, r2 = source, and it jumps
 *   through the size table at 0x06055C44)
 *   mov #16,r3 / mov.b r3,@r2            -> block[4] = 16
 *   mov r15,r5 / add #1,r5 = &block[5]   -> bsr 0x060B27DA with r4 = r4
 *   mov #16,r0 / mov.b @(r0,r14),r0      -> byte r4+16
 *   mov.b r0,@(4,r2) with r2 = &block[4] -> block[8] = byte r4+16
 *   mov r15,r5 / add #5,r5 = &block[9]   -> bsr 0x060B27DA with r4 = r4+8
 *   pool 0x060B2830 = 0x060B7A5E, called with r4 = 0 and r5 = &block[4]
 *   (`mov #0,r4` is the jsr delay slot). That wrapper pushes an 8-byte
 *   argument block on the stack (`mov r15,r6`) and calls FUN_060B7A70 with
 *   r7 = 1.
 * r0 is unused after the calls; the routine is void. */
extern void FUN_060b7a48(u32 dst);
extern void FUN_060b27da(u32 src, u32 dst);
extern void FUN_060b7a5e(u32 a1, u32 dst);

void FUN_060b279c(u8 *p)
{
    u8 block[12];

    FUN_060b7a48((u32)(block + 4));
    block[4] = 16;
    FUN_060b27da((u32)p, (u32)(block + 5));
    block[8] = p[16];
    FUN_060b27da((u32)(p + 8), (u32)(block + 9));
    FUN_060b7a5e(0, (u32)(block + 4));
}
