/* ROM 0x0601BBE8 */
// @func 0x0601BBE8 MATCHING
#include "sh2.h"

/* Mirror of FUN_0601bbb8 with the tests swapped: a positive +0x2C is
 * copied into +0x28, otherwise a negative +0x28 is copied into +0x2C. */
typedef struct {
    s32 pad00[10];  /* 0x00 .. 0x24 */
    s32 f_28;       /* 0x28 */
    s32 f_2c;       /* 0x2C */
} Obj_0601bbe8;

void FUN_0601bbe8(Obj_0601bbe8 *a0)
{
    s32 v = a0->f_2c;

    if (v > 0) {
        a0->f_28 = v;
    } else {
        v = a0->f_28;
        if (v < 0)
            a0->f_2c = v;
    }
}
