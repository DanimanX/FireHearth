/* ROM 0x060094D8 */
// @func 0x060094D8 DECOMPILED
#include "sh2.h"

/* Maps a character/menu code to a width or line count.
 *
 * The listing compares the argument (r4, parked in r14) against 39, 41, 42 and
 * 67 and returns 10 for any of them (`mov #10,r0` before the shared epilogue).
 * Otherwise FUN_06027f50(code) is called; its result is sign-extended to a
 * word (`exts.w r0,r0`) and only an all-zero result yields 4, everything else
 * yields 10. */
extern s32 FUN_06027f50(u32 code);

s32 FUN_060094d8(u32 code)
{
    if (code == 39 || code == 41 || code == 42 || code == 67)
        return 10;
    if ((s16)FUN_06027f50(code) == 0)
        return 4;
    return 10;
}
