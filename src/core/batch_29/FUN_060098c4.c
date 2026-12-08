/* ROM 0x060098C4 */
// @func 0x060098C4 DECOMPILED
#include "sh2.h"

/* Maps a record's state halfword to a small index.
 *
 * Evidence:
 *   `mov #92,r0` / `mov.w @(r0,r4),r0` loads the halfword at obj+92 (sign
 *   extended by mov.w).
 *   States 1 and 2 return the byte at obj+251: the inline pool word
 *   0x0600988A is 0x00FB, used as `mov.b @(r0,r4),r0` in the rts delay slot
 *   (so the byte is returned sign-extended).
 *   State 4 classifies the halfword at obj+20: the inline pool words
 *   0x0600988C..0x06009892 are 0x00C8 (200), 0x00CA (202), 0x00D2 (210) and
 *   0x00D4 (212); the comparisons are `cmp/ge`/`cmp/gt` against the
 *   zero-extended value (`extu.w`), giving 0 for 200..202, 1 for 210..212
 *   and 2 otherwise.
 *   Any other state falls through to the plain `rts`, which returns r0 as
 *   loaded - i.e. the state halfword itself. */
s32 FUN_060098c4(u8 *obj)
{
    s32 state = *(s16 *)(obj + 92);

    if (state == 1 || state == 2)
        return (s32)(s8)*(u8 *)(obj + 251);   /* 0x00FB */

    if (state == 4) {
        u32 v = *(u16 *)(obj + 20) & 0xFFFF;

        if (v >= 200 && v <= 202)
            return 0;
        if (v >= 210 && v <= 212)
            return 1;
        return 2;
    }

    return state;
}
