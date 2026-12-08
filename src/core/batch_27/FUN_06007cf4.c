/* ROM 0x06007CF4 */
// @func 0x06007cf4 DECOMPILED
#include "sh2.h"

/* Three-way dispatch on the third argument (`mov r6,r0`; r6 is the mode).
 * The arguments are spilled to an 8-byte frame (r5 at [r15], r7 at [r15+4])
 * only so the branches can pick them up again; r4 is copied to r14, which
 * supplies the second argument of cases 1 and 2.
 *
 *   mode 0 -> FUN_06005308(r4, r7)      (r5 = [r15+4] in the delay slot)
 *   mode 1 -> FUN_06005324(r5, r4)      (r5 = r14)
 *   mode 2 -> FUN_0600539a(r5, r4)      (r5 = r14)
 *   other  -> the result starts out as r4 (arg 1) and is not overwritten
 *
 * Every path funnels through `mov r0,r4` at 0x06007D32 and `mov r4,r0` at
 * 0x06007D34, so all three callees are used as value-returning here even
 * though the other translation units describe two of them as void. */
extern u32 FUN_06005308(u32 a0, u32 idx);
extern u32 FUN_06005324(u32 obj, u32 value);
extern u32 FUN_0600539a(u32 a0, u32 a1);

u32 FUN_06007cf4(u32 a, u32 b, u32 mode, u32 d)
{
    u32 r = a;

    switch (mode) {
    case 0:
        r = FUN_06005308(a, d);
        break;
    case 1:
        r = FUN_06005324(b, a);
        break;
    case 2:
        r = FUN_0600539a(b, a);
        break;
    default:
        break;
    }
    return r;
}
