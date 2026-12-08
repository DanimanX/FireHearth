/* ROM 0x0600CE9A */
// @func 0x0600CE9A DECOMPILED
#include "sh2.h"

extern s32 FUN_0600ced2(u32, u32, u32, u32, u32);

/* Second entry point of the routine whose body starts at 0x0600CEAC (that
 * block has no symbol of its own and is reached only by the `bra` at
 * 0x0600CEA8, after the scratch frame at sp+0/sp+4 has been popped).
 *
 * The argument pair (r4, r5) is moved to (r5, r6) while r4 becomes the
 * pointer held at 0x060A481C, so the pair fields at +28/+32 are exchanged
 * between the global object and the object passed in, and the original second
 * argument (still in r6 at 0x0600CEBC) is pushed twice as stack arguments --
 * only the first of the two words is read by FUN_0600ced2 (`mov.l @(4,r15)`),
 * the second is the 8-byte alignment pad, so it is passed once here.
 *
 * The return value is FUN_0600ced2's (the tail `bra` makes it the result). */
s32 FUN_0600ce9a(u32 a, u32 b)
{
    u32 *obj = (u32 *)*(vu32 *)0x060A481C;
    u32 *arg = (u32 *)a;

    return FUN_0600ced2(obj[7], obj[8], arg[7], arg[8], b);
}
