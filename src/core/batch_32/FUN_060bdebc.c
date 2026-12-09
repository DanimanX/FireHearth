/* ROM 0x060BDEBC */
// @func 0x060BDEBC DECOMPILED
#include "sh2.h"

#define G_060BDF08 (*(u16 *)0x060BDF08)

extern void FUN_060b7a48(u8 *record, u32 second, u32 third);
extern void FUN_060b7a5e(u16 value, u8 *record);

/* Builds an 8-byte record on the stack from its three arguments:
   byte 0 = tag 97, word 2 = second, byte 4 = first, word 6 = third.
   The record is handed to a helper before it is filled in, then to a
   second helper together with the global word at 0x060BDF08. */
void FUN_060bdebc(u8 first, u16 second, u16 third)
{
    u8 record[8];

    FUN_060b7a48(record, second, third);

    record[0] = 97;
    *(u16 *)&record[2] = second;
    record[4] = first;
    *(u16 *)&record[6] = third;

    FUN_060b7a5e(G_060BDF08, record);
}
