/* ROM 0x0600C516 */
// @func 0x0600c516 DECOMPILED
#include "sh2.h"

/* Saves the three words at obj+28/+32/+36 into a 12-byte frame, calls
 * FUN_0600b3e0(obj + 20) (`add #20,r4` in its `jsr` delay slot) and then
 * FUN_0600c560(obj), and writes the saved words back.  Nothing is returned. */
extern void FUN_0600b3e0(u32 p);
extern void FUN_0600c560(u32 *obj);

void FUN_0600c516(u32 *obj)
{
    u32 save0 = obj[7];
    u32 save1 = obj[8];
    u32 save2 = obj[9];

    FUN_0600b3e0((u32)(obj + 5));
    FUN_0600c560(obj);
    obj[7] = save0;
    obj[8] = save1;
    obj[9] = save2;
}
