/* ROM 0x060ACA88 */
// @func 0x060aca88 DECOMPILED
#include "sh2.h"

/* Writes the three bytes of the arguments into the control halfword at
 * 0x060C3528+14 (0x060C3536), one field per call:
 *
 *   r4 (arg 1) -> bits 0..7   (mask 0xFFF0, `extu.b` value)
 *   r5 (arg 2) -> bits 5..12  (mask 0xFFDF, `shll2 shll2 shll`, i.e. << 5)
 *   r6 (arg 3) -> bits 4..11  (mask 0xFFEF, `shll2 shll2`, i.e. << 4)
 *
 * Before each field patch FUN_060563cc is called with r0 = 1, r1 = 1 and
 * r2 = 0x060C3568; that routine reads its operands from r0/r1/r2 (the SDK's
 * hand-written bit-inserter), so the three values are forwarded in that
 * order here and the C-level meaning is exact even though GCC will place
 * them in r4-r6.  FUN_060563cc saves and restores r4-r6, which is why the
 * incoming arguments (r14 = 1 is only the constant handed to it) survive the
 * calls.  Nothing is returned. */
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3536 (*(volatile u16 *)0x060C3536)   /* 0x060C3528 + 14 */

extern void FUN_060563cc(u32 value, u32 field, u32 *dst);

void FUN_060aca88(u32 a, u32 b, u32 c)
{
    u16 v;

    FUN_060563cc(1, 1, (u32 *)0x060C3568);
    v = G_060C3536;
    G_060C3536 = (u16)((v & 0xFFF0) | (u8)a);

    FUN_060563cc(1, 1, (u32 *)0x060C3568);
    v = G_060C3536;
    G_060C3536 = (u16)((v & 0xFFDF) | ((u8)b << 5));

    FUN_060563cc(1, 1, (u32 *)0x060C3568);
    v = G_060C3536;
    G_060C3536 = (u16)((v & 0xFFEF) | ((u8)c << 4));
}
