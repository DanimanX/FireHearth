/* ROM 0x060B25BC */
// @func 0x060B25BC DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *pkt);
extern u32 FUN_060b7a5a(u32 a, void *pkt, void *out);

/* Builds a two-byte command (opcode 3, then the low byte of the first
 * argument) in a buffer prepared by FUN_060b7a48, executes it with
 * FUN_060b7a5a, and copies the second word of FUN_060b7a5a's 8-byte result
 * area back through the second argument.
 *
 * Frame (24 bytes, sp+0..sp+23):
 *   sp+0  = r5 (second argument, spilled at 0x060B25C4)
 *   sp+4  = r4 (first argument, spilled at 0x060B25C0)
 *   sp+8  = first word of the result area given to FUN_060b7a5a through r6
 *           (`mov r15,r6` / `add #8,r6`)
 *   sp+12 = second word of that area; it is the word copied out
 *   sp+16 = command buffer, whose address is r4 for the first call
 *           (`mov r15,r4` / `add #16,r4` in the `jsr` delay slot).
 * Order matters: FUN_060b7a48(sp+16) runs *before* the two command bytes are
 * written, i.e. it prepares the buffer, and only then are
 * *(u8 *)(sp+16) = 3 and *(u8 *)(sp+17) = `extu.b` of the spilled first
 * argument stored (0x060B25DA and 0x060B25E4).
 * The FUN_060b7a5a call passes r4 = 0 (`mov #0,r4` in the `jsr` delay slot),
 * r5 = sp+16 and r6 = sp+8.  Its result is moved to r4, *r5(argument) =
 * *(u32 *)(sp+12), and r4 is returned from the `rts` delay slot
 * (`mov r4,r0`). */
u32 FUN_060b25bc(u32 a, u32 *out)
{
    u8  pkt[4];                             /* sp+16 */
    u32 area[2];                            /* sp+8, sp+12 */
    u32 r;

    FUN_060b7a48(pkt);                      /* r4 = sp+16, buffer set-up */

    pkt[0] = 3;                             /* mov #3,r3 / mov.b r3,@r2 */
    pkt[1] = (u8)a;                         /* extu.b r3,r0 / mov.b r0,@(1,r2) */

    r = FUN_060b7a5a(0, pkt, area);         /* r4 = 0, r5 = sp+16, r6 = sp+8 */

    *out = area[1];                         /* mov.l @(12,r15),r1 */
    return r;                               /* mov r4,r0          */
}
