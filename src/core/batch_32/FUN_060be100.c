/* ROM 0x060BE100 */
// @func 0x060BE100 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u32 *record);
extern void FUN_060b7a5e(u32 length);

/* Builds a 12-byte record on the stack from the given value,
   hands it to the record handler, then submits it with a length of 64. */
void FUN_060be100(u32 value)
{
    u32 record[3];

    record[0] = value;
    FUN_060b7a48(record);
    ((u8 *)record)[4] = 48;
    ((u8 *)record)[8] = (u8)value;
    FUN_060b7a5e(64);
}
