/* ROM 0x060B52C0 */
// @func 0x060B52C0 DECOMPILED
#include "sh2.h"

/* 12-byte (3-longword) record copy from the object table into a0:
 *     r1 = a0 (destination), r2 = *0x060C46C8 + 0xB8 (source), r0 = 12,
 *     jsr the SHC record-copy helper at 0x06055C34.
 * That helper dispatches on r0 (byte count) and its case 12 (12 >> 2 == 3)
 * copies 3 longwords from r2 to r1. r0/r1/r2 are the Hitachi compiler's
 * helper registers, not C arguments, so the original source was a plain
 * 12-byte struct/record assignment (compiled with -size in the ROM). */
#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

typedef struct { u32 w[3]; } Record12;

void FUN_060b52c0(Record12 *dst)
{
    *dst = *(const Record12 *)(G_060C46C8 + 0xB8);
}
