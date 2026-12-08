/* ROM 0x06025634 */
// @func 0x06025634 DECOMPILED
#include "sh2.h"

extern s32 FUN_060215a4(u8 *obj, u8 *p, u32 limit);
extern void FUN_060255d8(u8 *obj);

/* Advances the byte counter at +268 while it still disagrees with the byte at
 * +269 and reports whether the two matched.
 *   FUN_060215A4(obj, obj + 252, 0x00020000): the pointer is `mov.w
 *   0x06025712 (252) + r14` and the limit is pool 0x0602571C; a zero result
 *   takes the early `return 0` path.
 *   obj[268] (pool 0x06025714 = 268) is compared with obj[269] (the same
 *   literal + 1): equal -> return 1.
 *   Otherwise obj[268] is incremented (byte store, so it wraps) and
 *   FUN_060255D8(obj) is called with obj in the `bsr` delay slot; it refreshes
 *   the fields at +0xFC/+0x100 from the table at +0x108, then the routine
 *   returns 0. */
s32 FUN_06025634(u8 *obj)
{
    if (FUN_060215a4(obj, (u8 *)(obj + 252), 0x00020000u) == 0)
        return 0;

    if (obj[268] == obj[269])
        return 1;

    obj[268] = (u8)(obj[268] + 1);
    FUN_060255d8(obj);
    return 0;
}
