/* ROM 0x06030A4A */
// @func 0x06030A4A DECOMPILED
#include "sh2.h"

extern void FUN_06030d8a(s32 a, s32 b, s32 c);

/* 0x0606C946: s16 table indexed by argument 1.
 * 0x0606C94C: base of 4-byte records (two s16 fields) indexed by the table
 * value plus argument 2. The purpose of neither table is known here. */
void FUN_06030a4a(s32 idx, s32 sub)
{
    s32 i = ((volatile s16 *)0x0606C946)[idx] + sub;
    volatile s16 *rec = (volatile s16 *)(0x0606C94C + i * 4);

    FUN_06030d8a(rec[0], rec[1], i);
}
