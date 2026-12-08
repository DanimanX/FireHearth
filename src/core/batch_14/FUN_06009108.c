/* ROM 0x06009108 */
// @func 0x06009108 DECOMPILED
#include "sh2.h"

/* Copies a descriptor into the object: the word at +0x00 goes to +0x14, the
 * longs at +0x08 and +0x04 go to +0x44 and +0x40, and the word at +0x0C goes
 * to +0x84.  When the byte at +0x54 is still clear, the word at +0x52 is
 * preset to 0xFFFD (-3).  Order follows the ROM (word, +0x44, +0x40, the
 * 0xFFFD default, +0x84); 0x84 is a pool offset because it does not fit the
 * signed 8-bit `mov #imm`. */
void FUN_06009108(u8 *obj, const u8 *src)
{
    if (src != 0) {
        *(volatile u16 *)(obj + 0x14) = *(const volatile u16 *)(src + 0);
        *(volatile u32 *)(obj + 0x44) = *(const volatile u32 *)(src + 8);
        *(volatile u32 *)(obj + 0x40) = *(const volatile u32 *)(src + 4);
        if (*(volatile u8 *)(obj + 0x54) == 0)
            *(volatile u16 *)(obj + 0x52) = 0xfffd;
        *(volatile u16 *)(obj + 0x84) = *(const volatile u16 *)(src + 12);
    }
}
