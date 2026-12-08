/* ROM 0x0600FB84 */
// @func 0x0600FB84 DECOMPILED
#include "sh2.h"

extern u32 FUN_060aeeb0(u32, u32, u32, u32, u32);

/* Re-arms a three-word callback payload:
 *   FUN_060aeeb0(0, 0x13F, w[+4] & 0x1FF, w[+6] & 0x1FF, w[+8] & 0x1FF)
 * with the words taken from 0x060C3556 and the mask 0x1FF held in r13 (pool
 * word, too large for `mov #imm`).  The 5th argument is pushed first
 * (mov.l r0,@-r15 of the +8 word). */
void FUN_0600fb84(void)
{
    const u8 *p = (const u8 *)0x060c3556;

    FUN_060aeeb0(0, 0x013f,
                 *(const volatile u16 *)(p + 4) & 0x01ff,
                 *(const volatile u16 *)(p + 6) & 0x01ff,
                 *(const volatile u16 *)(p + 8) & 0x01ff);
}
