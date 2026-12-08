/* ROM 0x060B4580 */
// @func 0x060B4580 DECOMPILED
#include "sh2.h"

extern void FUN_060b7c68(u32 a);
extern void FUN_060b8976(u32 a0, u32 a1);

/* Twin of FUN_060b4186: on a0 == 0 it tail-calls FUN_060b7c68 with the same
 * literal 0x0504, otherwise it forwards both arguments to FUN_060b8976. */
void FUN_060b4580(u32 a0, u32 a1)
{
    if (a0 == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    FUN_060b8976(a0, a1);
}
