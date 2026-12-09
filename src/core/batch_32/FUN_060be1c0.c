/* ROM 0x060BE1C0 */
// @func 0x060BE1C0 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *record);
extern void FUN_060b7a5e(u32 size);

/* Builds an 8-byte record on the stack, initializes it through
   FUN_060b7a48, fills it from the three arguments and then hands the
   fixed size 64 to FUN_060b7a5e. */
void FUN_060be1c0(u32 byte_source, u32 record_word0, u32 record_word4)
{
    u32 saved_byte_source;
    u32 saved_record_word0;
    u32 saved_record_word4;
    u8  record[8];

    saved_byte_source = byte_source;
    saved_record_word0 = record_word0;
    saved_record_word4 = record_word4;

    FUN_060b7a48(record);

    *(u32 *)&record[0] = saved_record_word0;
    record[1] = 64;
    *(u32 *)&record[4] = saved_record_word4;
    record[5] = (u8)saved_byte_source;

    FUN_060b7a5e(64);
}
