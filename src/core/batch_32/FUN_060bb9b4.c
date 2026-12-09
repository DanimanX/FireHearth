/* ROM 0x060BB9B4 */
// @func 0x060BB9B4 DECOMPILED
#include "sh2.h"

#define G_060BBA00 (*(u16 *)0x060BBA00)
#define G_060BBA02 (*(u16 *)0x060BBA02)
#define G_060BBA04 (*(u16 *)0x060BBA04)

/* Picks one of three stored values according to the bits set in the flag word:
   bit 64 selects the first entry, otherwise bit 16 selects between a cleared
   value (when bit 8 is also set) and the second entry, otherwise the third
   entry is used. */
u32 FUN_060bb9b4(u32 flags)
{
    u32 selected;

    if (flags & 64) {
        selected = G_060BBA00;
    } else if (flags & 16) {
        if (flags & 8)
            selected = 0;
        else
            selected = G_060BBA02;
    } else {
        selected = G_060BBA04;
    }

    return selected;
}
