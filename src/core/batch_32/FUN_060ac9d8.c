/* ROM 0x060AC9D8 */
// @func 0x060AC9D8 DECOMPILED
#include "sh2.h"

#define G_060C264E (*(u16 *)0x060C264E)
#define G_060C54D8 (*(u16 *)0x060C54D8)
#define G_060ACA7E (*(u16 *)0x060ACA7E)

/* Validates two byte parameters, packs bitfield flags into a word,
   stores the result, and ensures a secondary flag is nonzero. */
void FUN_060ac9d8(u32 flags, u32 byte_a, u32 byte_b)
{
    u32 ext_a;
    u32 ext_b;
    u32 result = 0;
    u32 mask;
    u32 shifted;

    ext_a = byte_a & 0xFF;
    if ((s32)ext_a < 0) goto store_result;

    ext_b = byte_b & 0xFF;
    if ((s32)ext_b < 0) goto store_result;

    if ((s32)ext_b >= 17) goto store_result;

    ext_b = byte_b & 0xFF;
    if ((s32)ext_b >= 17) goto store_result;

    if (flags == 0) goto store_result;

    ext_b = byte_b & 0xFF;
    ext_a = byte_a & 0xFF;

    mask = flags & 4;
    shifted = (ext_b - 1) * 4;
    shifted = shifted + (ext_a - 1);
    shifted = shifted & 0xFFFF;

    result = shifted * 256;
    result = result & 0xFFFF;
    if (mask == 0) {
        result = result | 1;
    }

    mask = flags & 8;
    if (mask != 0) {
        result = result | 2;
    }

    mask = flags & 16;
    if (mask != 0) {
        result = result | 4;
    }

    mask = flags & 32;
    if (mask != 0) {
        result = result | 8;
    }

    mask = flags & 1;
    if (mask != 0) {
        result = result | 16;
    }

    mask = flags & 2;
    if (mask != 0) {
        result = result | 1;
    }

    mask = flags & G_060ACA7E;
    if (mask != 0) {
        result = result | 2;
    }

store_result:
    G_060C264E = (u16)result;

    if ((G_060C54D8 & 0xFFFF) == 0) {
        G_060C54D8 = 1;
    }
}
