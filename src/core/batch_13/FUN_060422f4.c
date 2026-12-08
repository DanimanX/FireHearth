/* ROM 0x060422F4 */
// @func 0x060422F4 DECOMPILED
#include "sh2.h"

extern void FUN_0604226e(u32 a0, s32 ch);

/* Emits every character of the NUL-terminated string in argument 2 through
 * FUN_0604226e and returns a pointer past the terminator. Byte loads are
 * sign-extended by the SH-2, hence s8. */
s8 *FUN_060422f4(u32 a0, s8 *s)
{
    while (*s) {
        FUN_0604226e(a0, *s);
        s++;
    }
    return s;
}
