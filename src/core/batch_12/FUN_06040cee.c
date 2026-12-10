/* ROM 0x06040CEE */
// @func 0x06040CEE DECOMPILED
#include "sh2.h"

/* Writes three of the four 16-bit coordinates of an object, each only when
 * the corresponding argument is non-zero (0 means "keep current"):
 *   +0x18 and +0x20 = a, +0x1A = b, +0x1E = c
 *   exts.w r5/r6/r7,r1 ; tst r1,r1 ; bt -> skip
 * +0x1C is left alone; offset +0x20 receives the same value as +0x18. */
typedef struct {
    u8 pad00[0x18];
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    s16 f20;
} Obj06040cee;

void FUN_06040cee(Obj06040cee *obj, s16 a, s16 b, s16 c)
{
    if (a) {
        obj->f18 = a;
        obj->f20 = a;
    }
    if (b)
        obj->f1a = b;
    if (c)
        obj->f1e = c;
}
