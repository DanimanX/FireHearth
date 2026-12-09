/* ROM 0x060BFABE */
// @func 0x060bfabe DECOMPILED
#include "sh2.h"

/*
 * memmove(dest, src, count)
 *
 * Copies count bytes from src to dest.  When dest lies above src the copy
 * runs top-down so an overlapping source is not destroyed before it is read;
 * when dest is at or below src the copy runs bottom-up.  Identical pointers
 * copy nothing.
 */
void FUN_060bfabe(u8 *dest, u8 *src, s32 count)
{
    if (dest >= src) {
        /* Overlapping-with-dest-above case: only copy when dest > src. */
        if (dest > src) {
            dest += count;
            src += count;
            while (count-- >= 0) {
                src--;
                *--dest = *src;
            }
        }
        return;
    }

    /* Non-overlapping or dest below src: copy forwards, one byte at a time. */
    while (count-- >= 0) {
        *dest++ = *src++;
    }
}
