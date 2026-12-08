/* ROM 0x0600F934 */
// @func 0x0600F934 DECOMPILED
#include "sh2.h"

/* Boot/state reset sequence.
 *   r3 = pool 0x0600FA28 = 0x060A481C; r2 = *(u32 *)0x060A481C is spilled,
 *   then `mov.l r1,@-r15` pushes pool 0x0600FA40 = 0x0605A6F6 as the fifth
 *   argument of FUN_0600B07C; the `jsr` delay slot does `add #20,r4`, so the
 *   record pointer is *(u32 *)0x060A481C + 20.  r7 was cleared at entry
 *   (`mov #0,r7`), so the fourth argument is 0:
 *       FUN_0600B07C(*(u32 *)0x060A481C + 20, 1, 0, 0, 0x0605A6F6);
 *   (FUN_0600B07C stores r5 at +72, r6 at +74, r7 at +80 and +100, and the
 *   stack word at +84 and +104, which is why the fifth value is pushed.)
 *   FUN_0600AEEB0(1, 0x013F, 0, 0, 0): pool 0x0600FA44 = 0x0600AEEB0,
 *   r4 = 1 in the `jsr` delay slot, `mov.w 0x0600FA24,r5` = 0x013F, r6 = 0,
 *   r7 = 0 and `mov.l r3,@-r15` (r3 = 0) pushes the fifth argument.
 *   FUN_0602C8CA(*(u32 *)0x0609AC00): pool 0x0600FA48 = 0x0609AC00,
 *   r4 loaded in the delay slot.
 *   FUN_0601E034() with no arguments (pool 0x0600FA50).
 *   Finally zeroes the two bytes 0x0609AB09 / 0x0609AB0A (pools 0x0600FA38 /
 *   0x0600FA3C).  void. */
extern void FUN_0600b07c(u32 p, u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060aeeb0(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 FUN_0602c8ca(u32 a);
extern u32 FUN_0601e034(void);

void FUN_0600f934(void)
{
    FUN_0600b07c(*(u32 *)0x060A481C + 20, 1, 0, 0, 0x0605A6F6);
    FUN_060aeeb0(1, 0x013F, 0, 0, 0);
    FUN_0602c8ca(*(u32 *)0x0609AC00);
    FUN_0601e034();
    *(u8 *)0x0609AB09 = 0;
    *(u8 *)0x0609AB0A = 0;
}
