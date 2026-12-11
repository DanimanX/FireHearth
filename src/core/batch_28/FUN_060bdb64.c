/* ROM 0x060BDB64 */
// @func 0x060BDB64 DECOMPILED
#include "sh2.h"

/* Polls the CD/device state: FUN_060bdabc(local) fills an 8-byte frame slot
 * and a first word of 4 returns 1.  Otherwise FUN_060bdace(0) is called and a
 * zero result returns 2.  When it succeeds the two High Work RAM words at
 * 0x060C47FC and 0x060C4800 are dereferenced (the second one is loaded in the
 * `jsr` delay slot) and handed to FUN_060b7c28, after which 0 is returned. */
extern void FUN_060bdabc(u32 *out);
extern u32  FUN_060bdace(u32 code);
extern void FUN_060b7c28(u32 a, u32 b);

#define G_060C47FC (*(volatile u32 *)0x060C47FC)
#define G_060C4800 (*(volatile u32 *)0x060C4800)

s32 FUN_060bdb64(void)
{
    u32 state[2];
    s32 res;

    FUN_060bdabc(state);
    if (state[0] == 4)
        return 1;

    res = FUN_060bdace(0);
    if (res == 0)
        return 2;

    FUN_060b7c28(G_060C47FC, G_060C4800);
    return 0;
}
