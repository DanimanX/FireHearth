/* ROM 0x060AAD90 */
// @func 0x060aad90 DECOMPILED
#include "sh2.h"

/* Zeroes a 15-byte record: two longs at +0/+4 and seven bytes at +8..+0xE.
 * The original clears through a u8 zero value (every store is preceded by
 * `extu.b`), which is reproduced here. */
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;
    u8 f0c;
    u8 f0d;
    u8 f0e;
} Rec060aad90;

void FUN_060aad90(Rec060aad90 *p)
{
    p->f00 = 0;
    p->f04 = 0;
    p->f08 = 0;
    p->f09 = 0;
    p->f0a = 0;
    p->f0b = 0;
    p->f0c = 0;
    p->f0d = 0;
    p->f0e = 0;
}
