/* ROM 0x060B5A50 */
// @func 0x060B5A50 DECOMPILED
#include "sh2.h"

/* Nine-argument getter: copies selected fields of the record at `obj` into
 * whichever output pointers are non-NULL (every one of them is tested with
 * `tst / bt` before the store):
 *
 *   r5  -> *(u32 *)(obj + 0)
 *   r6  -> *(u32 *)(obj + 4)
 *   r7  -> *(u32 *)(obj + 16)
 *   arg5 (stack @+0)  -> *(u32 *)(obj + 20)
 *   arg6 (stack @+4)  -> *(u32 *)(obj + 16) - *(u32 *)(obj + 24)
 *   arg7 (stack @+8)  -> (u32)*(u8 *)(obj + 14)      -- `mov.b` + `extu.b`
 *   arg8 (stack @+12) -> (u32)*(u8 *)(obj + 15)
 *
 * The values are stored as words (`mov.l rX,@rY`) even for the two byte
 * fields.  Called by FUN_060b4ae8 in this directory with the first three
 * pointers NULL and the role of arg8 taken by a local status word. */
void FUN_060b5a50(u8 *obj, u32 *r5, u32 *r6, u32 *r7,
                  u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8)
{
    if (r5 != 0)
        *r5 = *(volatile u32 *)(obj + 0);
    if (r6 != 0)
        *r6 = *(volatile u32 *)(obj + 4);
    if (r7 != 0)
        *r7 = *(volatile u32 *)(obj + 16);
    if (arg5 != 0)
        *arg5 = *(volatile u32 *)(obj + 20);
    if (arg6 != 0)
        *arg6 = *(volatile u32 *)(obj + 16) - *(volatile u32 *)(obj + 24);
    if (arg7 != 0)
        *arg7 = (u32)*(volatile u8 *)(obj + 14);
    if (arg8 != 0)
        *arg8 = (u32)*(volatile u8 *)(obj + 15);
}
