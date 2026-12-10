/* ROM 0x0601DEEC */
// @func 0x0601DEEC MATCHING
#include "sh2.h"

/* True when both flag bytes at +16 and +17 are zero; each one is tested with
 * `tst r0,r0` / `bf` and the success value 1 is materialised in the `rts`
 * delay slot. Offsets 16/17 are out of the `mov.b @(disp,r4)` range, which is
 * why both loads go through r0. */
typedef struct {
    u8 pad00[16];   /* 0x00 .. 0x0F */
    s8 f_10;        /* 0x10 */
    s8 f_11;        /* 0x11 */
} Obj_0601deec;

s32 FUN_0601deec(Obj_0601deec *o)
{
    return (o->f_10 == 0 && o->f_11 == 0) ? 1 : 0;
}
