/* ROM 0x06029FE4 */
// @func 0x06029FE4 DECOMPILED
#include "sh2.h"

/* Byte load from the array of 52-byte records that follows the one used by
 * FUN_06027f16 (same index scaling, base 0x06068B3C).  The listing uses
 * `mov.b`, which zero-extends, so the returned value is unsigned even though
 * the decompiler casts it to `char`. */
#define G_06068B3C 0x06068B3Cu

u32 FUN_06029fe4(u32 index)
{
    return *(u8 *)(G_06068B3C + (s16)(index * 52u));
}
