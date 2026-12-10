/* ROM 0x0600BF82 */
// @func 0x0600BF82 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
} Obj0600bf82;

extern void FUN_0600bf1c(u32 a, u32 b, Obj0600bf82 *p);

/* Runs FUN_0600bf1c with the +8 word of the third argument temporarily
 * cleared, then restores it. The saved value is kept on the stack (the
 * original spills it with `mov.l r3,@r15`), so it survives the call. */
void FUN_0600bf82(u32 a, u32 b, Obj0600bf82 *p)
{
    u32 saved = p->f08;

    p->f08 = 0;
    FUN_0600bf1c(a, b, p);
    p->f08 = saved;
}
