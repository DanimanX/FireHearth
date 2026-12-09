/* ROM 0x0600D19E */
// @func 0x0600D19E DECOMPILED
#include "sh2.h"

/* Maps a small selector byte (0..7) to a swapped partner value;
   any other selector is returned unchanged. */
u32 FUN_0600d19e(s8 selector)
{
    s8 selector_sign_extended = selector;

    switch (selector_sign_extended)
    {
        case 0:
            return 1;
        case 1:
            return 0;
        case 2:
            return 3;
        case 3:
            return 2;
        case 4:
            return 7;
        case 5:
            return 6;
        case 6:
            return 5;
        case 7:
            return 4;
        default:
            return (u32)selector_sign_extended;
    }
}
