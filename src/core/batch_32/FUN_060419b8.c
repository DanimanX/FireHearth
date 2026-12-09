/* ROM 0x060419B8 */
// @func 0x060419B8 DECOMPILED
#include "sh2.h"

/* Base of the high work RAM table that this routine indexes into. */
#define G_060A6C10 ((u8 *)0x060A6C10)

extern void FUN_06040cca(u32 handler, u8 value);

/*
 * Picks one 24-byte record out of the high work RAM table using a byte
 * wrapped index, runs the record's handler when one is registered, and
 * finally stores the supplied byte at offset 5 of that record.
 */
void FUN_060419b8(u32 record_index, u8 value)
{
    u8 *record;
    u32 handler;

    /* offset = (record_index * 24) truncated to 8 bits, added to the table base */
    record = G_060A6C10 + ((record_index * 24) & 0xFF);

    handler = *(u32 *)(record + 20);

    if (handler != 0)
        FUN_06040cca(handler, value);

    record[5] = value;
}
