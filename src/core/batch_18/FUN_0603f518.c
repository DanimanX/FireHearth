/* ROM 0x0603F518 */
// @func 0x0603F518 DECOMPILED
#include "sh2.h"

extern void FUN_060b03a4(u32 a, u32 b, u32 c, u16 *v, s16 x);

/* Builds an eight-halfword table from the four halfwords pointed to by p and
 * passes it to FUN_060b03a4 together with the first three arguments and the
 * fifth (stack) argument.
 *
 * Frame: sp -= 20 after r14 and pr are saved; r14 = sp+4 is the local block.
 * With v[i] meaning the halfword at r14 + 2*i, the stores are, in order:
 *   v[0] = p[0]   (0x0603F528)
 *   v[1] = p[1]   (0x0603F530, `mov.w @(2,r7)`)
 *   v[4] = p[2]   (0x0603F534, r1 = r7+4)
 *   v[5] = p[3]   (0x0603F538, `mov.w @(2,r1)`)
 *   v[2] = p[2]   (0x0603F53E, pointer spilled to sp+0 and reloaded)
 *   v[3] = p[1]   (0x0603F544)
 *   v[6] = p[0]   (0x0603F54E, pointer spilled to sp+0 again)
 *   v[7] = p[3]   (0x0603F554)
 * The fifth argument is read with `mov.w @(30,r15)` -- sp+30 with sp = frame-20
 * is the caller's first stack word at +2, i.e. the low half of a halfword
 * argument pushed by the caller; `mov.w` sign-extends it into r0, r3 = r0 and
 * `mov.l r3,@-r15` pushes that word as the fifth argument, which is why the
 * parameter is declared s16.  r7 for the call is the local block (`mov r14,r7`
 * in the `jsr` delay slot); r4, r5 and r6 are never written, so arguments 1-3
 * are forwarded untouched.
 * r0 is not set afterwards, so the routine is void. */
void FUN_0603f518(u32 a, u32 b, u32 c, const u16 *p, s16 x)
{
    u16 v[8];

    v[0] = p[0];                            /* mov.w @r7,r0        */
    v[1] = p[1];                            /* mov.w @(2,r7),r0    */
    v[4] = p[2];                            /* mov.w @r1,r0        */
    v[5] = p[3];                            /* mov.w @(2,r1),r0    */
    v[2] = p[2];                            /* mov.w @r1,r2        */
    v[3] = p[1];                            /* mov.w @(2,r7),r0    */
    v[6] = p[0];                            /* mov.w @r7,r2        */
    v[7] = p[3];                            /* mov.w @(2,r1),r0    */

    FUN_060b03a4(a, b, c, v, x);            /* jsr @r3, delay mov r14,r7 */
}
