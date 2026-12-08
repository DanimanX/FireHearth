/* ROM 0x0602D046 */
// @func 0x0602D046 DECOMPILED
#include "sh2.h"

extern void thunk_thunk_FUN_06006706(u32 p);

#define G_060A4918 (*(volatile u32 *)0x060A4918)
#define G_060A491C (*(volatile u32 *)0x060A491C)

/* If the first High Work RAM pointer of the pair is live, hand both to
 * thunk_thunk_FUN_06006706 (a 4-byte thunk to FUN_06006706, i.e. a buffer
 * free) and clear them. The first call's argument is the value r4 already
 * holds from the test. */
void FUN_0602d046(void)
{
    if (G_060A4918) {
        thunk_thunk_FUN_06006706(G_060A4918);
        thunk_thunk_FUN_06006706(G_060A491C);
        G_060A4918 = 0;
        G_060A491C = 0;
    }
}
