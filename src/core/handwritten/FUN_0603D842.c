/* ROM 0x0603D842 */
// @func 0x0603D842 DECOMPILED
#include "sh2.h"

/* Writes two sprite/primitive descriptors: the first with arg3 biased by +14,
 * the second with arg3 + 56 and arg1 biased by +64. Both go through the same
 * helper FUN_0603bdbc(dst, attr, size).
 *
 *   frame[0] = a0; frame[1] = a1;                   (halfwords)
 *   FUN_0603bdbc(frame[0],     frame[1], a2 + 14);
 *   FUN_0603bdbc(frame[0] + 64, frame[1], 56);      <- tail call
 *
 * The 12-byte frame only materialises the halfword arguments; r5 is a copy of
 * r4 at entry, so a1 is the second parameter. */
extern void FUN_0603bdbc(u16 dst, u16 attr, u16 size);

void FUN_0603d842(u16 a0, u16 a1, u16 a2)
{
    FUN_0603bdbc(a0, a1, (u16)(a2 + 14));
    FUN_0603bdbc((u16)(a0 + 64), a1, 56);
}
