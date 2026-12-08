/* ROM 0x060B7A70 */
// @func 0x060B7A70 DECOMPILED
#include "sh2.h"

/* Publishes an 8-byte block, with the interrupt mask raised while the shared
 * buffer at 0x060C4748 is updated.
 *
 *   mov r6,r14 / `mov.l r7,@r15`        -> r6 is a block pointer, r7 a flag
 *   pool 0x060B7A94 = 0x060B78DE        -> r0 = FUN_060B78DE(a1, a2, block);
 *        that wrapper (0x060B78DE) masks SR itself and returns its inner
 *        result in r4 -> r0. r13 = result; non-zero returns immediately
 *        (`bra 0x060B7AD6` with `mov r13,r0`).
 *   SR save/restore, verbatim: `stc sr,r0 / shlr2 / shlr2 / and #15` stores
 *        the old interrupt mask, then `stc sr,r0 / and 0xFF0F / or #240 /
 *        ldc r0,sr` raises the mask to 15 (word 0x060B7B18 = 0xFF0F).
 *   flag != 0 (`mov.l @r15,r0 / tst / bt`):
 *        pool 0x060B7B1C = 0x060C4748 with r5 = the same address and
 *        r4 = block (`mov r14,r4` in the bsr delay slot) -> FUN_060B7B24,
 *        which copies block[0..4] and the masked dword block[4] into the
 *        shared buffer.
 *   flag == 0: `mov.b @r14,r3 / mov.b r3,@r2` copies only block[0] to
 *        0x060C4748.
 *   restore: `mov.l @(4,r15),r0 / and #15 / shll2 / shll2` puts the old mask
 *        back in place, `stc sr,r2 / and 0xFF0F / or r2,r0 / ldc r0,sr`.
 *   r0 = r13 (`mov r13,r0` before the epilogue), so the return type is the
 *   inner result. */
extern u32 FUN_060b78de(u32 a, u32 b, u32 block);
extern void FUN_060b7b24(u32 block, u32 dst);

#define G_060C4748 0x060C4748u

u32 FUN_060b7a70(u32 a1, u32 a2, u8 *block, u32 flag)
{
    u32 r;
    u32 sr;
    u32 old;

    r = FUN_060b78de(a1, a2, (u32)block);
    if (r != 0)
        return r;
    __asm__ volatile ("stc sr,%0" : "=r"(sr));
    old = (sr >> 2 >> 2) & 15u;
    __asm__ volatile ("stc sr,%0" : "=r"(sr));
    __asm__ volatile ("ldc %0,sr" : : "r"((sr & 0xFF0Fu) | 0xF0u));
    if (flag != 0) {
        FUN_060b7b24((u32)block, G_060C4748);
    } else {
        *(vu8 *)G_060C4748 = block[0];
    }
    __asm__ volatile ("stc sr,%0" : "=r"(sr));
    __asm__ volatile ("ldc %0,sr" : : "r"((sr & 0xFF0Fu) | (old << 4)));
    return r;
}
