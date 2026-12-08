/* ROM 0x060BC48E */
// @func 0x060BC48E DECOMPILED
#include "sh2.h"

/* Opens the driver/context at 0x060C47F8 once and returns its usage counter:
 *
 *   obj = *(u32 *)0x060C47F8;
 *   if (obj->[48] == 1) return -5;          -- already open: EBUSY
 *   obj->[48] = 1;
 *   obj->[56] += 1;
 *   if ((s32)obj->[56] < 0) obj->[56] = 0;  -- `cmp/pz` / `bt`
 *   return (s32)obj->[56];
 *
 * The two fields are the word offsets 12 and 14 of the structure (`mov.l
 * @(48,r0)` / `@(56,r2)`), and the object pointer is reloaded from
 * 0x060C47F8 before each access, as the six `mov.l @r4,rX` loads show.
 * Called from src/core/batch_12/FUN_060bc0a2.c, which treats a negative
 * result as an error. */
#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

s32 FUN_060bc48e(void)
{
    u32 *obj;

    obj = (u32 *)G_060C47F8;
    if (obj[12] == 1)
        return -5;
    obj = (u32 *)G_060C47F8;
    obj[12] = 1;
    obj = (u32 *)G_060C47F8;
    obj[14] += 1;
    obj = (u32 *)G_060C47F8;
    if ((s32)obj[14] < 0) {
        obj = (u32 *)G_060C47F8;
        obj[14] = 0;
    }
    obj = (u32 *)G_060C47F8;
    return (s32)obj[14];
}
