/* ROM 0x0600F8F4 */
// @func 0x0600F8F4 DECOMPILED
#include "sh2.h"

/* Re-arms the draw-list head under the first entry of the object pointer
 * table and resets the two "list changed" flag bytes.
 *
 * Evidence:
 *   pool 0x0600FA28 = 0x060A481C (HIGH_WORK_RAM) is dereferenced
 *   (`mov.l @r3,r2`) and the result is spilled to the frame, reloaded with
 *   `mov.l @(4,r15),r4` and bumped by 20 in the jsr delay slot - i.e.
 *   the argument is `*0x060A481C + 20`.
 *   pool 0x0600FA2C = 0x0600B07C -> FUN_0600b07c(ptr, 1, 0, 0, stack 0):
 *   r5 = 1, r6 = r7 = 0 and the fifth argument is the zero word pushed at
 *   0x0600F908.  Only r4/r5/r6/r7 are read by the callee, so the prototype
 *   keeps all five parameters.
 *   `bsr 0x0600FB84` -> FUN_0600fb84 takes no register input (r4-r7 are all
 *   written before use); the delay slot pops the frame.
 *   pool 0x0600FA30 = 0x0609ABDC (HIGH_WORK_RAM) receives 0 in the delay slot
 *   of the pool 0x0600FA34 = 0x0601E004 -> FUN_0601e004() call, which takes
 *   no register input either.
 *   The inline pair 0x0600FA38 = 0x0609AB09 / 0x0600FA3C = 0x0609AB0A: the
 *   byte 2 is stored in the `bt/s` delay slot (so it always runs), while the
 *   zero store into 0x0609AB0A sits behind `tst r14,r14` on r14, which is
 *   loaded with `mov #0,r14` at entry and never written again - the branch is
 *   therefore always taken and that store never executes.  It is kept here so
 *   the shape of the original is visible. */
extern void FUN_0600b07c(u8 *p, u32 r5, u32 r6, u32 r7, u32 stack0);
extern void FUN_0600fb84(void);
extern void FUN_0601e004(void);

#define G_060A481C (*(u32 *)0x060A481C)

void FUN_0600f8f4(void)
{
    s32 flag = 0;   /* r14, constant zero in the listing */

    FUN_0600b07c((u8 *)(G_060A481C + 20), 1, 0, 0, 0);
    FUN_0600fb84();

    *(vu8 *)0x0609ABDC = 0;     /* delay slot of the FUN_0601e004 call */
    FUN_0601e004();

    *(vu8 *)0x0609AB09 = 2;     /* delay slot of the `bt/s` below */
    if (flag != 0)
        *(vu8 *)0x0609AB0A = 0;
}
