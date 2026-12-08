/* ROM 0x060BAAF4 */
// @func 0x060baaf4 DECOMPILED
#include "sh2.h"

/* Constructor: clears the words 0..4 of the object, stores 1 at word 5, zeroes
 * words 6, 7 and 8 (all with r13 = 0, `mov.l r13,@(disp,r14)`), calls
 * FUN_060bab36(obj, 1) - r5 = 1 comes from `mov #1,r3` / `mov r3,r5` - then
 * clears word 13 (+52) and calls FUN_060bab2a(obj, 3) (`mov #3,r5`).
 * The object pointer is returned (`mov r14,r0`). */
extern void FUN_060bab36(void *obj, u32 value);
extern u32 FUN_060bab2a(u32 p, u32 v);

u32 *FUN_060baaf4(u32 *obj)
{
    obj[0] = 0;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    obj[4] = 0;
    obj[5] = 1;
    obj[6] = 0;
    obj[7] = 0;
    obj[8] = 0;

    FUN_060bab36(obj, 1);

    obj[13] = 0;

    FUN_060bab2a((u32)obj, 3);

    return obj;
}
