/* ROM 0x06028720 */
// @func 0x06028720 DECOMPILED
#include "sh2.h"

/* Re-initialises records 1 and 2 of the table at 0x060A481C from record 0.
 *
 * The offset register r0 comes from a `mov.w @(disp,PC)` halfword load of the
 * literal pool word at 0x06028776, whose value is 0x00A2.  Store order, with
 * r0 = 0x00A2 and r1 = 0x060A481C:
 *   0x06028730  r5 = *r1 (record 0);  *(u8 *)(r5 + 0xA2) = 32  (`mov #32,r7`)
 *   0x06028734  r4 = *(u32 *)(r1 + 4) (record 1)
 *   0x06028736  *(u8 *)(r4 + 0xA2) = 32
 *   0x06028738  r0 += 1
 *   0x0602873A  *(u8 *)(r4 + 0xA3) = 48                        (`mov #48,r3`)
 *   then the byte at +24 and the words at +28 and +32 are copied from record
 *   0, and +40 / +44 are zeroed (`mov #0,r6`).
 * Record 2 repeats that from 0x06028752 on, with the pool word reloaded into
 * r0 at 0x06028744; record 0 is re-read at 0x0602875C through the stack spill
 * (`mov.l @r15,r2`), hence the fresh byte load from +24.
 * No argument is read, r0 is not set for the return value and the frame is
 * only the 4-byte spill, so the signature is (void). */
#define TBL_060A481C_AT(o) (*(u32 *)(0x060A481Cu + (o)))

void FUN_06028720(void)
{
    u32 r0;                                 /* record 0 */
    u32 r1;                                 /* record 1 */
    u32 r2;                                 /* record 2 */

    r0 = TBL_060A481C_AT(0);                /* mov r1,r5 / mov.l @r5,r5 */
    *(volatile u8 *)(r0 + 0xA2) = 32;       /* mov.b r7,@(r0,r5) */

    r1 = TBL_060A481C_AT(4);
    *(volatile u8 *)(r1 + 0xA2) = 32;       /* mov.b r7,@(r0,r4) */
    *(volatile u8 *)(r1 + 0xA3) = 48;       /* add #1,r0 / mov.b r3,@(r0,r4) */
    *(volatile u8 *)(r1 + 24) = *(volatile u8 *)(r0 + 24);
    *(volatile u32 *)(r1 + 28) = *(u32 *)(r0 + 28);
    *(volatile u32 *)(r1 + 32) = *(u32 *)(r0 + 32);
    *(volatile u32 *)(r1 + 40) = 0;
    *(volatile u32 *)(r1 + 44) = 0;

    r2 = TBL_060A481C_AT(8);
    *(volatile u8 *)(r2 + 0xA2) = 32;       /* r0 = 0x00A2, reloaded at 0x06028744 */
    *(volatile u8 *)(r2 + 0xA3) = 48;
    *(volatile u8 *)(r2 + 24) = *(volatile u8 *)(r0 + 24);
    *(volatile u32 *)(r2 + 28) = *(u32 *)(r0 + 28);
    *(volatile u32 *)(r2 + 32) = *(u32 *)(r0 + 32);
    *(volatile u32 *)(r2 + 40) = 0;
    *(volatile u32 *)(r2 + 44) = 0;
}
