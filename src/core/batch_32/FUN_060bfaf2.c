/* ROM 0x060BFAF2 */
// @func 0x060BFAF2 DECOMPILED
#include "sh2.h"

/* Copies count words from src to dst, forward or backward depending on ordering. */
void FUN_060bfaf2(u32 *dst, u32 *src, s32 count)
{
    u32 *read_ptr;
    u32 *write_ptr;
    u32 value;
    s32 i;

    if (src <= dst) {
        /* Forward copy */
        for (i = count; i >= 0; i--) {
            value = *src;
            src++;
            *dst = value;
            dst++;
        }
    } else {
        /* Backward copy */
        if (dst > src) {
            return;
        }
        dst += count * 4;
        src += count * 4;
        for (i = count; i >= 0; i--) {
            src -= 4;
            dst -= 4;
            value = *src;
            *dst = value;
        }
    }
}
