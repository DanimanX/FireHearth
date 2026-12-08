/* ROM 0x06038F98 */
// @func 0x06038F98 DECOMPILED
#include "sh2.h"

/* Two-level switch that advances a small state machine and reports each new
 * state by calling FUN_0601DB64(id) (pool 0x06038FCC, kept in r14 and reached
 * with `jsr @r14`).
 *
 *   mov.l 0x06038FD0,r4 = 0x060A4930   -> state byte
 *      0x06038FD8 = 0x060A4931        -> selector byte (`mov.b @r2,r0`)
 *      0x06038FD4 = 0x060A173C        -> 16-bit sub-selector (`mov.w @r3,r5`,
 *                                        sign extended, compared with #1,
 *                                        0x00A0, 0x00C0, 0x00D0, 0x00E0,
 *                                        0x00FE, 0x00FF, 4, 5, 6, 7)
 *   mov #12,r1 / cmp/hs r1,r0 / bf 0x06038FBE : selector >= 12 -> epilogue
 *   shll r0 / mova 0x06038FDC,r0 / mov.w @(r0,r1),r0 / braf r0
 *       -> jump table of 12 16-bit offsets at 0x06038FDC; braf at 0x06038FC6
 *          jumps to 0x06038FCA + offset:
 *          [0] 0x002A -> 0x06038FF4   [1] 0x0032 -> 0x06038FFC
 *          [2] 0x0086 -> 0x06039050   [3] 0x00A2 -> 0x0603906C
 *          [4] 0x00BE -> 0x06039088   [5] 0x00CA -> 0x06039094
 *          [6] 0x011E -> 0x060390E8   [7] 0x013A -> 0x06039104
 *          [8] 0x0158 -> 0x06039122   [9] 0x0174 -> 0x0603913E
 *          [10] 0x01A0 -> 0x0603916A  [11] 0x01D8 -> 0x060391A2
 *   `mov #-1`? no: the constants are the pool words 0x060390BE..0x060391BC,
 *   i.e. the message ids 0x1B58..0x1B66 and 0x1BCE used as FUN_0601DB64's
 *   argument. Two cases (9 with sub-selector 6, and 10 with 1) store a new
 *   state without reporting it; case 11 stores 1 and falls into the
 *   epilogue at 0x060391A4, which is also the target of the `bra` used as
 *   "no match". Every store is `mov.b rN,@r4` with r4 = 0x060A4930. */
extern void FUN_0601db64(u32 id);

#define G_060A4930 (*(vu8 *)0x060A4930)
#define G_060A4931 (*(vu8 *)0x060A4931)
#define G_060A173C (*(volatile s16 *)0x060A173C)

void FUN_06038f98(void)
{
    s32 sel;

    if (G_060A4931 >= 12)
        return;
    sel = (s32)G_060A173C;

    switch (G_060A4931) {
    case 0:
        G_060A4930 = 1;
        FUN_0601db64(0x1B58);
        break;
    case 1:
        if (sel == 1) {
            G_060A4930 = 0;
            FUN_0601db64(0x1B58);
        } else if (sel == 0x00A0) {
            G_060A4930 = 11;
            FUN_0601db64(0x1B66);
        } else if (sel == 0x00C0) {
            G_060A4930 = 2;
            FUN_0601db64(0x1B59);
        } else if (sel == 0x00D0) {
            G_060A4930 = 9;
            FUN_0601db64(0x1B5F);
        } else if (sel == 0x00E0) {
            G_060A4930 = 10;
            FUN_0601db64(0x1B60);
        }
        break;
    case 2:
        if (sel == 1) {
            G_060A4930 = 1;
            FUN_0601db64(0x1B59);
        } else {
            G_060A4930 = 3;
            FUN_0601db64(0x1BCE);
        }
        break;
    case 3:
        if (sel == 1) {
            G_060A4930 = 2;
            FUN_0601db64(0x1BCE);
        } else {
            G_060A4930 = 10;
            FUN_0601db64(0x1B61);
        }
        break;
    case 4:
        G_060A4930 = 5;
        FUN_0601db64(0x1B5B);
        break;
    case 5:
        if (sel == 1) {
            G_060A4930 = 4;
            FUN_0601db64(0x1B5B);
        } else if (sel == 0x00FE) {
            G_060A4930 = 10;
            FUN_0601db64(0x1B62);
        } else if (sel == 0x00FF) {
            G_060A4930 = 6;
            FUN_0601db64(0x1B5C);
        }
        break;
    case 6:
        if (sel == 1) {
            G_060A4930 = 5;
            FUN_0601db64(0x1B5C);
        } else {
            G_060A4930 = 7;
            FUN_0601db64(0x1B5D);
        }
        break;
    case 7:
        if (sel == 1) {
            G_060A4930 = 6;
            FUN_0601db64(0x1B5D);
        } else {
            G_060A4930 = 8;
            FUN_0601db64(0x1B5E);
        }
        break;
    case 8:
        if (sel == 1) {
            G_060A4930 = 7;
            FUN_0601db64(0x1B5E);
        } else {
            G_060A4930 = 9;
            FUN_0601db64(0x1B64);
        }
        break;
    case 9:
        if (sel == 1) {
            G_060A4930 = 8;
            FUN_0601db64(0x1B64);
        } else if (sel == 6) {
            G_060A4930 = 10;
        } else if (sel == 7) {
            G_060A4930 = 1;
            FUN_0601db64(0x1B5F);
        }
        break;
    case 10:
        if (sel == 1) {
            G_060A4930 = 9;
        } else if (sel == 4) {
            G_060A4930 = 5;
            FUN_0601db64(0x1B62);
        } else if (sel == 5) {
            G_060A4930 = 1;
            FUN_0601db64(0x1B60);
        } else if (sel == 6) {
            G_060A4930 = 3;
            FUN_0601db64(0x1B61);
        }
        break;
    case 11:
        G_060A4930 = 1;
        break;
    }
}
