/* ROM 0x0603C188 */
// @func 0x0603C188 DECOMPILED
#include "sh2.h"

/* Three 16-bit coordinates at 0x060A4D54, 0x060A4D56 and 0x060A4D5A plus a
 * mode/size word at 0x060A4CF4.  Moves the leader/trailer pair 16 units down
 * (and the third one up) while the leader is still above 8; once it reaches 8
 * the mode word is latched to 19 (0x13).
 *   mov.w @r4,r3 / cmp/ge #8 (bf -> move branch), so the comparison is signed
 *   on the sign-extended word load. */
#define G_060A4D54 (*(volatile s16 *)0x060A4D54)
#define G_060A4D56 (*(volatile s16 *)0x060A4D56)
#define G_060A4D5A (*(volatile s16 *)0x060A4D5A)
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)

void FUN_0603c188(void)
{
    if (G_060A4D54 < 8) {
        G_060A4D54 += 0x10;
        G_060A4D56 += 0x10;
        G_060A4D5A -= 0x10;
    } else {
        G_060A4CF4 = 0x13;
    }
}
