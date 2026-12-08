/* ROM 0x060BABFC */
// @func 0x060BABFC DECOMPILED
#include "sh2.h"

/* Bounded retry loop around FUN_060bacf2.
 *
 * The retry count comes from the state word at object+108+56: states 0..2 use
 * 2 tries when the word at +108+52 is non-zero and 1 try otherwise, every
 * other state uses 1.  FUN_060bacf2(object, second_argument) is called once
 * per try; a result of 7 ends the loop immediately, as does any result other
 * than 0 and 6, while 0 or 6 retries until the count is exhausted (the loop
 * guard is a signed cmp/ge against 0 before the first pass).  The last result
 * is returned in r0. */
extern s32 FUN_060bacf2(u32 object, u32 arg);

s32 FUN_060babfc(u32 object, u32 arg)
{
    u8 *p = (u8 *)(object + 108);
    s32 tries;
    s32 i;
    s32 result = 0;

    switch (*(const volatile u32 *)(p + 56)) {
    case 0:
    case 1:
    case 2:
        tries = (*(const volatile u32 *)(p + 52) != 0) ? 2 : 1;
        break;
    default:
        tries = 1;
        break;
    }

    for (i = 0; i < tries; i++) {
        result = FUN_060bacf2(object, arg);
        if (result == 7)
            break;
        if (result != 0 && result != 6)
            break;
    }

    return result;
}
