/* ROM 0x060B52C0 */
// @func 0x060B52C0 DECOMPILED
#include "sh2.h"

/* 12-word (48-byte) record copy from the object table into a0:
 *     r1 = a0 (destination), r2 = *0x060C46C8 + 0xB8 (source), r0 = 12,
 *     jsr the SHC record-copy helper at 0x06055C34.
 * That helper dispatches on r0 and its case 12 is the block
 *   mov.l @(44,r2),r0 ; mov.l r0,@(44,r1) ... down to offset 0
 * i.e. it copies r0 words from r2 to r1. r0/r1/r2 are the Hitachi compiler's
 * helper registers, not C arguments, so the original source was a plain
 * struct/record assignment; that is how it is written here. The record's
 * meaning is unknown, so the fields stay anonymous. */
#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

typedef struct { u32 w[12]; } Record48;

void FUN_060b52c0(Record48 *dst)
{
    *dst = *(const Record48 *)(G_060C46C8 + 0xB8);
}
