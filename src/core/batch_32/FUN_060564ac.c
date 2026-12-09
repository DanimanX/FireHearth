/* ROM 0x060564AC */
// @func 0x060564AC DECOMPILED
#include "sh2.h"

extern u8 *FUN_06056740(u8 *dst, u8 *src);

/* Copies bytes from src into dst, stopping just after a zero byte has been
   copied (the terminator is included).  When both pointers happen to be word
   aligned the aligned helper routine is tail-called instead.  Returns dst. */
u8 *FUN_060564ac(u8 *dst, u8 *src)
{
    u8 *out;
    u8 byte;

    if ((((u32)dst | (u32)src) & 3u) != 0) {
        out = dst;

        for (;;) {
            byte = *src++;
            *out++ = byte;
            if (byte == 0)
                break;

            byte = *src++;
            *out++ = byte;
            if (byte == 0)
                break;

            byte = *src++;
            *out++ = byte;
            if (byte == 0)
                break;

            byte = *src++;
            *out++ = byte;
            if (byte == 0)
                break;
        }

        return dst;
    }

    return FUN_06056740(dst, src);
}
