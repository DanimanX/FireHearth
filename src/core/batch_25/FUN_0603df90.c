/* ROM 0x0603DF90 */
// @func 0x0603DF90 DECOMPILED
#include "sh2.h"

extern u32 FUN_06006830(u32 a);
extern u32 FUN_06006da8(u32 a, u32 b, u32 c, u32 d);
extern s32 FUN_06006648(u32 a);
extern void FUN_06042e00(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void FUN_06042e04(void);
extern void FUN_06006952(u32 a, u32 b, u32 c);
extern s32 FUN_06006938(u32 a);

/* Handle of the opened stream (pool literal 0x060A4CF0). */
#define P_060A4CF0 (*(u32 *)0x060A4CF0)

/* Opens stream 0x060A94A0 (pool literal), converts the handle with
 * FUN_06006da8(handle,0,0,0) and checks it with FUN_06006648(converted).  The
 * check result is always stored into 0x060A4CF0 (the `mov.l r0,@r12` sits in
 * the bf/s delay slot).  A zero result runs the two FAIL helpers: the first
 * gets 0x060A94AC as a fifth (stack) argument (`mov.l r3,@-r15`, popped by
 * the `add #4,r15` in the next call's delay slot).  Both 0x06042E00 and
 * 0x06042E04 are 4-byte self-branches (`bra` to their own address), i.e. a
 * trap, so that path never returns; their r4-r7 arguments are the leftovers
 * of the previous call and are not part of any ABI here.  The normal path
 * calls FUN_06006952(handle, *0x060A4CF0, converted) and tail-calls
 * FUN_06006938(handle) with pr already restored, so r0 is its result. */
s32 FUN_0603df90(void)
{
    u32 h = FUN_06006830(0x060A94A0);
    u32 c;
    s32 v;

    c = FUN_06006da8(h, 0, 0, 0);
    v = FUN_06006648(c);
    P_060A4CF0 = (u32)v;
    if (v == 0) {
        FUN_06042e00(0, 0, 0, 0, 0x060A94AC);
        FUN_06042e04();
    }
    FUN_06006952(h, P_060A4CF0, c);
    return FUN_06006938(h);
}
