/* ROM 0x06040CEE */
// @func 0x06040CEE DECOMPILED
#include "sh2.h"

/* Writes three of the four 16-bit coordinates of an object, each only when
 * the corresponding argument is non-zero (0 means "keep current"):
 *   +0x18 and +0x20 = a, +0x1A = b, +0x1E = c
 *   exts.w r5/r6/r7,r1 ; tst r1,r1 ; bt -> skip
 * +0x1C is left alone; offset +0x20 receives the same value as +0x18. */
void FUN_06040cee(u8 *obj, s16 a, s16 b, s16 c)
{
    if (a != 0) {
        *(volatile s16 *)(obj + 0x18) = a;
        *(volatile s16 *)(obj + 0x20) = a;
    }
    if (b != 0)
        *(volatile s16 *)(obj + 0x1a) = b;
    if (c != 0)
        *(volatile s16 *)(obj + 0x1e) = c;
}
