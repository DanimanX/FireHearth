/* ROM 0x06005992 */
// @func 0x06005992 DECOMPILED
#include "sh2.h"

/* Selector byte setup.  The word at 0x060BFBCC (High Work RAM, read first)
 * picks one of a small set of mode codes:
 *
 *   0x060A1450 is set when the code is one of
 *       29, 36, 17, 33, 16, 26, 35, 13, 76, 73, 9
 *   0x060A1451 and 0x060A1430 are set when the code is 29 or 36.
 *
 * The four bytes 0x060A1430, 0x060A1450, 0x060A1451, 0x060A1452 are cleared
 * first (r5 = 0 is stored with `mov.b r5,@r6/@r7/@r2/@r1`); the code value is
 * live in r4 across the whole chain (`mov r4,r0` / `cmp/eq #imm,r0`), and
 * r5 is reloaded with 1 in the `bt/s` delay slot before the branch is taken.
 * No value is returned (r0 only ever holds the scratch copy of the code). */
#define G_060A1430 (*(volatile u8 *)0x060A1430)
#define G_060A1450 (*(volatile u8 *)0x060A1450)
#define G_060A1451 (*(volatile u8 *)0x060A1451)
#define G_060A1452 (*(volatile u8 *)0x060A1452)
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)

void FUN_06005992(void)
{
    u16 code = G_060BFBCC;

    G_060A1430 = 0;
    G_060A1451 = 0;
    G_060A1450 = 0;
    G_060A1452 = 0;

    if (code == 29 || code == 36 || code == 17 || code == 33 ||
        code == 16 || code == 26 || code == 35 || code == 13 ||
        code == 76 || code == 73 || code == 9)
        G_060A1450 = 1;

    if (code == 29 || code == 36) {
        G_060A1451 = 1;
        G_060A1430 = 1;
    }
}
