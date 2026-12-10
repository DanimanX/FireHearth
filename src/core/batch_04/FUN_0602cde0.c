/* ROM 0x0602CDE0 */
// @func 0x0602CDE0 DECOMPILED
#include "sh2.h"

/* Installs one handler address into four VBR-relative vector slots.
 *
 * The value stored is 0x0602CDD6, the 10-byte routine that immediately
 * precedes this one in the image (it is not a symbol of its own):
 *
 *     0602CDD6  mov   #0,r3
 *     0602CDD8  mov.l @(pool),r2      ; r2 = 0x2609E1C0
 *     0602CDDA  mov.b r3,@r2          ; *0x0609E1C0 = 0
 *     0602CDDC  bra   0x0602CDDC      ; spin forever (delay slot: nop)
 *
 * so this hands that "clear a flag, then hang" handler to the slots at
 * +0x10, +0x18, +0x24 and +0x28 of the vector table. Per the SH7604 map those
 * are general-illegal-instruction, reserved(0x18), DMA-address-error and NMI
 * (not yet cross-checked against the hardware manual; offsets are exact).
 *
 * `stc vbr,r4` has no C-level equivalent in this toolchain (sh2.h carries no
 * control-register accessors), so the read is exposed via `get_vbr()`. The
 * four `mov.l r5,@(disp,r4)` stores are the function body; the last one is in
 * the delay slot of `rts`. */
extern u32 get_vbr(void); /* SH-2: stc vbr,r0 */

void FUN_0602cde0(void)
{
    u32 vbr;

    vbr = get_vbr();
    *(volatile u32 *)(vbr + 0x10) = 0x0602CDD6u;
    *(volatile u32 *)(vbr + 0x18) = 0x0602CDD6u;
    *(volatile u32 *)(vbr + 0x24) = 0x0602CDD6u;
    *(volatile u32 *)(vbr + 0x28) = 0x0602CDD6u;
}
