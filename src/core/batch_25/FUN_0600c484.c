/* ROM 0x0600C484 */
// @func 0x0600C484 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b1b94(u32 a, u32 b);

/* Pointer table indexed by (x >> 6) * 4 bytes (pool literal 0x06056AF0,
 * used as the `@(r0,r4)` base register). */
#define TAB_06056AF0 ((u8 *)0x06056AF0)

/* Upper bound of the x index (mov.w pool word at 0x0600C54E); the second
 * lookup walks the table backwards from it. */
#define G_0600C54E (*(u16 *)0x0600C54E)

/* Fills the two +40/+44 fields of the object with FUN_060b1b94() results.
 * The index is `(u16)x >> 6` scaled back by `shll2` (i.e. a byte offset of
 * 4 per 64 units); the second lookup uses `C - x` and negates the table
 * entry (`neg r4,r4` in the jsr delay slot).  Both calls forward y in r5.
 * The caller saved r5 in the stack frame only to reload the same value, so
 * the second argument is a plain word. */
void FUN_0600c484(u8 *obj, u32 x, u32 y)
{
    u32 off;

    off = ((u16)x >> 6) << 2;
    *(u32 *)(obj + 40) = FUN_060b1b94(*(u32 *)(TAB_06056AF0 + off), y);
    off = ((u16)(G_0600C54E - x) >> 6) << 2;
    *(u32 *)(obj + 44) = FUN_060b1b94(-(s32)*(u32 *)(TAB_06056AF0 + off), y);
}
