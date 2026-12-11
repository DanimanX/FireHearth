/* ROM 0x06056368 */
// @func 0x06056368 DECOMPILED
#include "sh2.h"

extern void mkr_strcpy(void);

#define FN_060564AC ((void (*)(u32, u32))(void *)mkr_strcpy)

/* String copy wrapper; the callee is the 4-bytes-at-a-time strcpy at
 * 0x060564AC, which reads its pointers from **r0 and r1** (`mov r0,r4` /
 * `mov.b @r1+,r0`), matching FUN_06055d2c. The wrapper sets them up with
 * `mov r5,r1` just before the call-target load and `mov r4,r0` in the `jsr`
 * delay slot, and returns `dst` in r0 (set by mkr_strcpy). */
u32 FUN_06056368(u32 dst, u32 src)
{
    FN_060564AC(dst, src);
    return dst;
}
