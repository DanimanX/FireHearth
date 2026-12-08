/* ROM 0x06039390 */
// @func 0x06039390 DECOMPILED
#include "sh2.h"

/* Validates the 16-bit mode word at 0x060BFBCC and latches it:
 *
 *   v = *(u16 *)0x060BFBCC;                 (`mov.w @r14,r3`, r14 = pool
 *                                            literal 0x060BFBCC)
 *   *(u16 *)0x060A1738 = v;
 *   if (FUN_06027f50(v) != 0) return 1;     (r4 = the mode word; result is
 *                                            `exts.w`-sign-extended, then
 *                                            `tst`/`bt`)
 *   if (v == 0 || v == 15 || v == 16 ||
 *       v == 1 || v == 5 || v == 41) return 1;   (five `cmp/eq` immediates:
 *                                            0F, 10, 01, 05, 29 after the
 *                                            zero test, all `bt` to return 1)
 *   if (FUN_0601dbae(0x03D6) == 1) return 1; (r4 = the inline word at
 *                                            0x0603941C; compare `#1,r0`)
 *   *(u16 *)0x060A47DA = 0;                 (r3 = 0)
 *   *(u16 *)0x060A47DC = 1;                 (`mov.w r0,@(2,r4)`, r0 = 1)
 *   *(u16 *)0x060A173C = 0x0100;            (inline word at 0x0603941E)
 *   return 0;
 *
 * NOTE ON THE SIZE: symbols.txt gives 0x78 bytes, ending at 0x06039408 in the
 * middle of the last block. The `bra`/`bt` paths jump over the inline literal
 * words at 0x060393B0..0x060393C2 (0x00D0/0x00FE/0x00E0/0xFFFF and the two
 * pointers) to 0x060393C4, and the routine finally returns at
 * 0x06039418/0x0603941A; 0x0603941C..0x0603942A holds its literal words.
 * The whole routine is reproduced here. */
extern s32 FUN_06027f50(u16 idx);
extern u32 FUN_0601dbae(u16 idx);

s32 FUN_06039390(void)
{
    u16 v = *(volatile u16 *)0x060BFBCC;

    *(volatile u16 *)0x060A1738 = v;

    if (FUN_06027f50(v) != 0)
        return 1;

    v = *(volatile u16 *)0x060BFBCC;
    if (v == 0 || v == 15 || v == 16 || v == 1 || v == 5 || v == 41)
        return 1;

    if (FUN_0601dbae(0x03D6) == 1)
        return 1;

    *(volatile u16 *)0x060A47DA = 0;
    *(volatile u16 *)0x060A47DC = 1;
    *(volatile u16 *)0x060A173C = 0x0100;

    return 0;
}
