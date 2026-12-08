/* ROM 0x06031502 */
// @func 0x06031502 DECOMPILED
#include "sh2.h"

/* Calls virtual slot 7 (offset 0x1C) of the interface installed at
 * 0x06000354, passing the live 0x060A49BC value as arg 1 plus a 40-byte
 * scratch frame, and returns the absolute value of the result.
 *   r5 = caller's r4  (both kept for the call)
 *   v  = iface->vtbl[7](*(u32*)0x060A49BC, r4, &frame[1], 1)
 *   return v < 0 ? -v : v
 * The stack frame exists only to give the callee a 4th argument. */
#define P_IFACE (*(volatile u32 *)0x06000354)
#define G_ARG   (*(volatile u32 *)0x060A49BC)

s32 FUN_06031502(u32 a0)
{
    u32 frame[10];
    s32 (*fn)(u32, u32, u32 *, u32) =
        (s32 (*)(u32, u32, u32 *, u32)) * (volatile u32 *)(P_IFACE + 0x1C);

    s32 v = fn(G_ARG, a0, &frame[1], 1);
    return v < 0 ? -v : v;
}
