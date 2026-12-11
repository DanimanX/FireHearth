/* ROM 0x060B4186 */
// @func 0x060B4186 DECOMPILED
#include "sh2.h"

extern void FUN_060b7c68(u32 a);
extern void FUN_060b89a8(u8 **a0, u32 a1);

/* Both arms are tail calls.  When a0 is 0 the routine just forwards the
 * literal 0x0504 (a fixed value of unknown meaning, loaded with `mov.w`) to
 * FUN_060b7c68; otherwise it passes both arguments to FUN_060b89a8.  The
 * `mov r5,r14` in the delay slot runs unconditionally. */
void FUN_060b4186(u8 **a0, u32 a1)
{
    register u32 x = a1;

    if (a0 == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    FUN_060b89a8(a0, x);
}
