/* ROM 0x0601CFE4 */
// @func 0x0601CFE4 DECOMPILED
#include "sh2.h"

/* Feeds record byte +1 into the level helper, then tail-calls it with the
 * record index still in r5 (a0), i.e.
 *   FUN_0601d0b8(record[a0].field_1, a0);
 * The byte is loaded with `mov.b`, which zero-extends it, and the record base
 * 0x060BFC4B is 0x060BFC4A + 1 (the same 10-byte records as FUN_0601cfcc).
 * FUN_0601d0b8 computes `record[a0].level(+2) + value` as a signed byte and
 * clamps it, i.e. this is the "add field_1 to the level" operation. */
extern void FUN_0601d0b8(u32 value, u32 index);

#define G_060BFC4B ((volatile u8 *)0x060BFC4B)

void FUN_0601cfe4(u32 a0)
{
    FUN_0601d0b8(G_060BFC4B[(s8)(10 * a0)], a0);
}
