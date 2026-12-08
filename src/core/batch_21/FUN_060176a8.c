/* ROM 0x060176A8 */
// @func 0x060176A8 DECOMPILED
#include "sh2.h"

/* Guarded state transition for the object at r4.
 *
 * Rejection tests, in listing order (each falls to the shared epilogue at
 * 0x0601770A, which restores pr and returns):
 *   mov.l 0x06017750,r3 = 0x060A4859 / mov.b @r3,r0 / tst / bf
 *   mov.l 0x06017754,r3 = 0x0609AB98 / same test  (the second one is a bf,
 *        the first a `bf/s` with `mov r4,r14` in its delay slot)
 *   word 0x06017732 = 0x00F0 -> obj->[0xF0] != 0
 *                     (`mov.l @(r0,r14),r0`)
 *   mov.l @(36,r14),r1 != 0
 *   obj->[12] equal to 14, 10, 11, 12 or 13 (five `cmp/eq` in a row)
 *   pool 0x06017758 = 0x0609AB14 -> `mov.l @(28,r2),r3`, then
 *        shlr16 / shlr2 / shlr2 / and #3 (i.e. bits 20..21 of the word),
 *        which must be 3.
 * Only then: pool 0x0601775C = 0x0601E004 is called with r4 = 3
 * (`mov #3,r4` before the word test), and the routine tail-jumps to
 * 0x0601678C with r4 = the object:
 *   mov r14,r4 / lds.l @r15+,pr / bra 0x0601678C / mov.l @r15+,r14
 * so the function is void. */
extern void FUN_0601e004(u32 v);
extern void FUN_0601678c(u8 *obj);

void FUN_060176a8(u8 *obj)
{
    u32 w;

    if (*(vu8 *)0x060A4859 != 0)
        return;
    if (*(vu8 *)0x0609AB98 != 0)
        return;
    if (*(vu32 *)(obj + 0xF0) != 0)
        return;
    if (*(vu32 *)(obj + 36) != 0)
        return;
    if (obj[12] == 14)
        return;
    if (obj[12] == 10)
        return;
    if (obj[12] == 11)
        return;
    if (obj[12] == 12)
        return;
    if (obj[12] == 13)
        return;
    w = *(vu32 *)(0x0609AB14u + 28);
    w = w >> 16;
    w = w >> 2;
    w = w >> 2;
    if ((w & 3) != 3)
        return;
    FUN_0601e004(3);
    FUN_0601678c(obj);
}
