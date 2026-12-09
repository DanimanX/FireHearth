/* ROM 0x060BE362 */
// @func 0x060BE362 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *object);
extern void FUN_060b7a5e(u32 size);

/* Builds a 16-byte record on the stack: constructs the sub-object held at
   offset 8, tags it with 68, copies the low byte of each argument into the
   tag area, then releases the 64-byte scratch block. */
void FUN_060be362(u32 first_value, u32 second_value)
{
    u8 record[16];

    FUN_060b7a48(record + 8);

    record[8]  = 68;
    record[9]  = (u8)second_value;
    record[12] = (u8)first_value;

    FUN_060b7a5e(64);
}
