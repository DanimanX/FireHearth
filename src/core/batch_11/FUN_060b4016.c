/* ROM 0x060B4016 */
// @func 0x060b4016 DECOMPILED
#include "sh2.h"

/* Error/assert helper; 0x0504 comes from a literal pool entry. */
extern void FUN_060b7c68(u32);

/* Generic dispatcher: a null object is reported through FUN_060b7c68(0x0504);
 * otherwise the function pointer at (*obj)+0x16C is tail-called with obj. */
void FUN_060b4016(u32 obj)
{
    if (obj == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    ((void (*)(u32)) * (volatile u32 *)(*(volatile u32 *)obj + 0x16C))(obj);
}
