/* ROM 0x0600D194 */
// @func 0x0600D194 DECOMPILED
#include "sh2.h"

/* Table lookup: the low nibble of the index selects one of 16 bytes of High
 * Work RAM. `mov.b` sign-extends the element, so the table is read signed;
 * `extu.w` masks the half-word index before the `and #15`. */
s32 FUN_0600d194(u16 idx)
{
    return ((s8 *)0x06058178)[(u32)(idx & 0xF)];
}
