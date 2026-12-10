/* ROM 0x0601DCC2 */
// @func 0x0601DCC2 DECOMPILED
#include "sh2.h"

/* True when the +0x24 pointer is null and the state byte at +0x0C is 1.
 * Both tests branch to one shared `return 0` in the ROM. */
typedef struct {
    u8 pad00[12];   /* 0x00 .. 0x0B */
    s8 f_0c;        /* 0x0C */
    u8 pad0d[23];   /* 0x0D .. 0x23 */
    u32 f_24;       /* 0x24 */
} Obj_0601dcc2;

s32 FUN_0601dcc2(Obj_0601dcc2 *a0)
{
    if (a0->f_24 == 0 && a0->f_0c == 1)
        return 1;
    return 0;
}
