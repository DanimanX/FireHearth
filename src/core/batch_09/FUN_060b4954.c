/* ROM 0x060B4954 */
// @func 0x060B4954 DECOMPILED
#include "sh2.h"

extern void FUN_060b54be(u32 p);
extern void FUN_060b5aa8(u32 p);
extern void FUN_060b553a(u32 p);

/* Tears down `p` when it is non-NULL, then always tail-jumps to FUN_060b553a
 * with a literal 0 (r4 is set to 0 right before the `bra`). */
void FUN_060b4954(u32 p)
{
    if (p != 0) {
        FUN_060b54be(p);
        FUN_060b5aa8(p);
    }
    FUN_060b553a(0);
}
