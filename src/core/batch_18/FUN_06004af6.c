/* ROM 0x06004AF6 */
// @func 0x06004AF6 DECOMPILED
#include "sh2.h"

/* Publishes two handler addresses into a 32-bit table and raises the VBlank
 * request bit of the SMPC status halfword.
 *
 * Evidence, in order of the listing:
 *   0x0607AF8C  byte counter: `mov.b @r4,r0` / `add #1,r0` / `mov.b r0,@r4`,
 *               then `add #-1,r0` / `extu.b` / `shll2` recovers the *old*
 *               zero-extended value and turns it into a 4-byte index;
 *   0x060A6CE8  table base (`mov.l r3,@(r0,r6)`), stride 4;
 *   0x000101EE  first stored value (pool 0x06004B60);
 *   0x25F80000  halfword read, ORed with 0x00008000 (pool 0x06004B68) and
 *               written back, then mirrored to 0x060C262C;
 *   0x000101F2  second stored value (pool 0x06004B70), written from the `rts`
 *               delay slot at 0x06004B28, i.e. on the way out.
 * The counter is read from memory twice (the second read sees the value the
 * first store left there), so both halves must stay separate volatile
 * accesses. r4-r7 are never read as arguments and r0 is not set as a return
 * value, so the signature is (void). */
#define G_0607AF8C (*(volatile u8  *)0x0607AF8C)
#define G_060A6CE8_AT(i) (*(volatile u32 *)(0x060A6CE8u + (i)))
#define G_25F80000 (*(volatile u16 *)0x25F80000)
#define G_060C262C (*(volatile u16 *)0x060C262C)

void FUN_06004af6(void)
{
    u8  idx;
    u16 v;

    idx = G_0607AF8C;                       /* mov.b @r4,r0      */
    G_0607AF8C = (u8)(idx + 1);             /* add #1 / mov.b r0,@r4 */
    G_060A6CE8_AT((u32)idx * 4) = 0x000101EEu;

    v = G_25F80000;                         /* mov.w @r7,r5      */
    v = (u16)(v | 0x8000u);                 /* or r3,r5          */
    G_25F80000 = v;                         /* mov.w r5,@r7      */
    G_060C262C = v;                         /* mov.w r5,@r2      */

    idx = G_0607AF8C;                       /* mov.b @r4,r0 again */
    G_0607AF8C = (u8)(idx + 1);
    G_060A6CE8_AT((u32)idx * 4) = 0x000101F2u;  /* rts delay slot */
}
