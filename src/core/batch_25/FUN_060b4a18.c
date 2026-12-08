/* ROM 0x060B4A18 */
// @func 0x060B4A18 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b553a(u32 a);

/* Base of the object/stream table (pool literal 0x060C46C8). */
#define P_060C46C8 (*(u32 *)0x060C46C8)

/* Closes a stream.  A null argument is rejected with -11 (`mov #-11,r4`)
 * through a tail call to FUN_060b553a(); the `add #4,r15` and the pr restore
 * are already done, so that call returns straight to our caller.  Otherwise
 * the object at arg+12 is looked up: the word at +28 (arg+40) scales by 16
 * (`shll2;shll2`) into the block at P_060C46C8+4, the pointer is parked at
 * sp+0, the dword at +12 of that block is called with the object in r4, its
 * result replaces the stack slot, FUN_060b553a(0) is called and the saved
 * result is returned. */
u32 FUN_060b4a18(u32 obj)
{
    u32 *p;
    u32 r;

    if (obj == 0)
        return (u32)FUN_060b553a((u32)-11);
    p = (u32 *)(P_060C46C8 + 4 + *(u32 *)(obj + 40) * 16);
    r = ((u32 (*)(u32))p[3])(obj + 12);
    FUN_060b553a(0);
    return r;
}
