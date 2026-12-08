/* ROM 0x060B3FC0 */
// @func 0x060B3FC0 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b8bae(u32);

/* With a non-null object, tail-calls the virtual function at vtable+0x170
 * (`mov.w 0x60b4038` pool word = 0x0170, vtable word at object+0). With a
 * null object it walks slots 0..31 through FUN_060b8bae and calls the same
 * virtual on every non-null result. */
void FUN_060b3fc0(u32 obj)
{
    s32 i;

    if (obj == 0) {
        for (i = 0; i < 32; i++) {
            u32 o = FUN_060b8bae((u32)i);

            if (o != 0) {
                u32 vt = *(vu32 *)o;

                ((void (*)(u32))(*(vu32 *)(vt + 0x170)))(o);
            }
        }
    } else {
        u32 vt = *(vu32 *)obj;

        ((void (*)(u32))(*(vu32 *)(vt + 0x170)))(obj);
    }
}
