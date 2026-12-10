/* ROM 0x060BAA2E */
// @func 0x060BAA2E DECOMPILED
#include "sh2.h"

/* Field-wise structure copy: two leading words verbatim, then four
 * single bytes that the original permutes (src+25 -> dst+10, src+9 -> dst+11,
 * src+10 -> dst+8, src+11 -> dst+9).  The permutation is hard evidence from
 * the offsets; the meaning of the bytes is unknown. */
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;
    u8 pad[13];
    u8 f19;
} Rec060baa2e;

void FUN_060baa2e(Rec060baa2e *dst, const Rec060baa2e *src)
{
    dst->f00 = src->f00;
    dst->f04 = src->f04;
    dst->f0a = src->f19;
    dst->f0b = src->f09;
    dst->f08 = src->f0a;
    dst->f09 = src->f0b;
}
