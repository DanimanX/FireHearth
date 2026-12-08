/* ROM 0x060AD124 */
// @func 0x060AD124 DECOMPILED
#include "sh2.h"

/* Brings the six sound-driver modules up and clears the 8-entry table at
 * 0x060C3570 plus the two words that follow it.
 *
 * Evidence:
 *   `bsr 0x060ADDF0` (FUN_0600addf0) has no argument setup - that callee
 *   writes r4..r7 from pool literals before reading them - and r14 = 0 is set
 *   in its delay slot.
 *   The five calls through pools 0x060AD1A0 = 0x060AE360, 0x060AD1A4 =
 *   0x060AE43C, 0x060AD1A8 = 0x060AE4CC, 0x060AD1AC = 0x060AE5A8 and
 *   0x060AD1B0 = 0x060AE664 are all argument-free (`nop` delay slots; those
 *   callees also overwrite r4-r7 first).
 *   The zeroing loop is at 0x060AD152: r0 = `extu.b r4` scaled by 4, r4
 *   incremented by 1, `extu.b r4` compared against r13 = 8, and
 *   pool 0x060AD19C = 0x060C3570 receiving r14 through `mov.l r14,@(r0,r12)`
 *   in the bf/s delay slot - 8 longwords, 0x060C3570..0x060C358C.
 *   pool 0x060AD1B4 = 0x060C3590 receives a zero longword and pool 0x060AD1B8
 *   = 0x060C35BC a zero byte. */
extern void FUN_0600addf0(void);
extern void FUN_0600ae360(void);
extern void FUN_0600ae43c(void);
extern void FUN_0600ae4cc(void);
extern void FUN_0600ae5a8(void);
extern void FUN_0600ae664(void);

void FUN_060ad124(void)
{
    s32 i;

    FUN_0600addf0();
    FUN_0600ae360();
    FUN_0600ae43c();
    FUN_0600ae4cc();
    FUN_0600ae5a8();
    FUN_0600ae664();

    for (i = 0; i < 8; i++)
        *(vu32 *)(0x060C3570 + i * 4) = 0;

    *(vu32 *)0x060C3590 = 0;
    *(vu8 *)0x060C35BC = 0;
}
