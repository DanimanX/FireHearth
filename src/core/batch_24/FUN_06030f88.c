/* ROM 0x06030F88 */
// @func 0x06030F88 DECOMPILED
#include "sh2.h"

/* Three {x, y} halfword pairs read from 0x060A48E0/0x060A48E4/0x060A48E8
 * (pool literals 0x0603105C, 0x06031054, 0x06031060) and written to
 * 0x060A49A0/0x060A49A4/0x060A49A8 (pool literals 0x06031058, 0x06031048,
 * 0x06031040 ... 0x06031050), with fixed offsets applied to the X words:
 *
 *   dst1.x = src1.x - 160;  dst1.y = src1.y;
 *   dst2.x = src2.x + (src0.x - 160);  dst2.y = src0.y;
 *   dst3.x = src3.x + 160;  dst3.y = src3.y;
 *
 * The -160 and +160 come from the words at 0x06031032 (0xFF60) and 0x06031034
 * (0x00A0); dst2.x accumulates in r5, the same register that held -160.  The
 * last store sits in the `rts` delay slot. */
typedef struct Pair {
    u16 x;  /* +0 */
    u16 y;  /* +2 */
} Pair;

#define SRC0 (*(Pair *)0x060A48E0)
#define SRC1 (*(Pair *)0x060A48E4)
#define SRC2 (*(Pair *)0x060A48E8)
#define DST0 (*(Pair *)0x060A49A0)
#define DST1 (*(Pair *)0x060A49A4)
#define DST2 (*(Pair *)0x060A49A8)

void FUN_06030f88(void)
{
    s32 v = -160;

    DST0.x = (u16)(SRC1.x + v);
    DST0.y = SRC1.y;

    v = v + SRC0.x;
    DST1.x = (u16)v;
    DST1.y = SRC0.y;

    DST2.x = (u16)(SRC2.x + 160);
    DST2.y = SRC2.y;
}
