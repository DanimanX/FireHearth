/* ROM 0x060270EC */
// @func 0x060270EC DECOMPILED
#include "sh2.h"

/* Encodes which of three byte flags is set, gated by a fourth one:
 *
 *   if ((u8)d == 0) return 0;               (`extu.b r7` / `tst` / `bf`)
 *   return 1 + 4*(u8)a + 2*(u8)b + (u8)c;   (nested `extu.b`/`tst`/`bf` tree)
 *
 * The listing tests r4, r5, r6 through nested branches that each end in
 * `rts` with an immediate result, which is exactly the tree below:
 *   a == 0, b == 0, c == 0 -> 1;  c != 0 -> 2
 *   a == 0, b != 0          -> 3 / 4
 *   a != 0, b == 0          -> 5 / 6
 *   a != 0, b != 0          -> 7 / 8
 * Every test is `extu.b` (unsigned, only the low byte matters). Writing the
 * returns as a single formula would lose the branch shape, so the tree is
 * kept.
 *
 * NOTE ON THE SIZE: symbols.txt gives 0x56 bytes, which ends in the middle of
 * the `extu.b r6,r6` at 0x06027140. The routine really ends with
 * `rts`/`nop` at 0x0602714C/0x0602714E (the next symbol, FUN_06027150,
 * starts right after); the two final cases return 7 and 8. The whole routine
 * is reproduced here. */
s32 FUN_060270ec(u32 a, u32 b, u32 c, u32 d)
{
    if ((u8)d == 0)
        return 0;

    if ((u8)a == 0) {
        if ((u8)b == 0) {
            if ((u8)c == 0)
                return 1;
            return 2;
        }
        if ((u8)c == 0)
            return 3;
        return 4;
    }

    if ((u8)b == 0) {
        if ((u8)c == 0)
            return 5;
        return 6;
    }
    if ((u8)c == 0)
        return 7;
    return 8;
}
