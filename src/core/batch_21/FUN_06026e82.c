/* ROM 0x06026E82 */
// @func 0x06026E82 DECOMPILED
#include "sh2.h"

/* Reads one item of `n` bytes through FUN_06006952 and returns it widened
 * according to n.
 *
 *   mov r5,r14                          -> n = arg2 (r6 of the callee too)
 *   pool 0x06026FE4 = 0x0609BF70        -> `mov.l @r5,r3 / add r14,r3 /
 *        mov.l r3,@r5`: a running byte counter in work RAM advanced by n
 *   pool 0x06026FDC = 0x06006952, r5 = buffer, r6 = n
 *   cmp/eq #2 / bf : n == 2 -> `mov.w @r13,r0` + `extu.w r0,r0`
 *   cmp/eq #4 / bf : n == 4 -> `mov.l @r13,r0` (no widening)
 *   otherwise       : n anything else -> `mov.b @r13,r0` + `extu.b r0,r0`
 * All three results land in r0 zero-extended, so the return type is u32. */
extern void FUN_06006952(u32 a1, u32 *out, u32 n);

#define G_0609BF70 (*(u32 *)0x0609BF70)

u32 FUN_06026e82(u32 a1, u32 n)
{
    u32 out;

    G_0609BF70 = G_0609BF70 + n;
    FUN_06006952(a1, &out, n);
    if (n == 2)
        return (u16)out;
    if (n == 4)
        return out;
    return (u8)out;
}
