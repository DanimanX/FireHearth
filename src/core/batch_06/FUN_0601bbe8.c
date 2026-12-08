/* ROM 0x0601BBE8 */
// @func 0x0601BBE8 DECOMPILED
#include "sh2.h"

/* Mirror of FUN_0601bbb8 with the tests swapped: a positive +0x2C is
 * copied into +0x28, otherwise a negative +0x28 is copied into +0x2C. */
void FUN_0601bbe8(s32 *a0)
{
    s32 v = a0[11];             /* +0x2C */

    if (v > 0) {                /* cmp/pl + bf 0x0601BBF2 */
        a0[10] = v;             /* +0x28, bra delay slot */
        return;
    }
    v = a0[10];                 /* +0x28 */
    if (v < 0)                  /* cmp/pz + bt 0x0601BBFA */
        a0[11] = v;             /* +0x2C */
}
