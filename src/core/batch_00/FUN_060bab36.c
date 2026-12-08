/* ROM 0x060BAB36 */
// @func 0x060BAB36 MATCHING
#include "sh2.h"

/* 32-bit field store at +0x2C of the object in r4.
 *   ROM: 00 0b (rts) / 14 5b (mov.l r5,@(44,r4))
 * The store is executed in the `rts` delay slot, so the original source did
 * not qualify the access `volatile`; GCC only schedules a store there for
 * ordinary memory. The field offset 44 = 0x2C fits the `mov.l @(disp,r4)`
 * displacement range, so it is addressed directly. r4 is read before any
 * write, so it is the only pointer argument; r5 is the value being stored.
 * The object type behind r4 is not recovered, so the field is named by its
 * offset only. */
void FUN_060bab36(void *obj, u32 value)
{
    *(u32 *)((u8 *)obj + 0x2C) = value;
}
