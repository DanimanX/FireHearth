/* ROM 0x060093B6 */
// @func 0x060093B6 DECOMPILED
#include "sh2.h"

/* Header layout implied by the listing: a halfword at +0, a halfword count at
 * +2 and a buffer pointer at +4. */
typedef struct Hdr {
    u16 field0;  /* +0  overwritten with the r5 argument */
    u16 field2;  /* +2  element count / stride base */
    u32 field4;  /* +4  buffer pointer */
} Hdr;

extern u32  FUN_060066ba(u32 base, u32 size);
extern void FUN_06042e00(u32 arg);
extern void FUN_06042e04(void);
extern void FUN_06055f78(u32 dst, u32 src, u32 count);

/* Grows (or refills) the buffer of a counted object by `b` elements:
 *
 *   idx = exts.w(b) + h->field2;                       (field2 re-read later)
 *   h->field4 = FUN_060066ba(h->field4, 2 * idx);       (always stored, the
 *                                                       store sits in the
 *                                                       bf/s delay slot)
 *   if (that returned 0) {
 *       FUN_06042e00(0x060A7694);                       (pool 0x06009470)
 *       FUN_06042e04();
 *   }
 *   FUN_06055f78(h->field4 + 2 * field2, r7, 2 * exts.w(b));
 *   h->field0 = r5;
 *   h->field2 = (u16)idx;
 *   return idx;
 *
 * The stack slot at +8 keeps the sign-extended r6 from before field2 is added,
 * which is what the copy count and the third argument are built from. */
s32 FUN_060093b6(Hdr *h, u16 a, s16 b, u32 c)
{
    s32 start = b;
    s32 idx = b;
    u32 res;

    idx += (s16)h->field2;

    res = FUN_060066ba(h->field4, (u32)idx * 2);
    h->field4 = res;

    if (res == 0) {
        FUN_06042e00(0x060A7694);
        FUN_06042e04();
    }

    FUN_06055f78(h->field4 + (u32)((s32)(s16)h->field2 * 2), c,
                 (u32)start * 2);

    h->field0 = a;
    h->field2 = (u16)idx;

    return idx;
}
