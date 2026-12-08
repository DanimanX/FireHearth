/* ROM 0x0602A1CA */
// @func 0x0602a1ca DECOMPILED
#include "sh2.h"

/* Stores `value` in the selector table at 0x060A16D0 + (s16)index, sets
 * bit 7 of 0x060C3568, then patches one 2-bit field of the halfword at
 * 0x060C3528+14 chosen by `index` (0..3):
 *
 *   index 0: 0xFFFC | value          (`bra` delay slot: `or r5,r0`)
 *   index 1: 0xFFF3 | value << 2
 *   index 2: 0xFFCF | value << 4
 *   index 3: 0xFF3F | value << 6     (three `shll2`, falls into the store)
 *   other:   no field write
 *
 * Both arguments are sign-extended from halfwords (`exts.w r4,r3` for the
 * table index, `exts.w r5,r7` for the field value); the byte store uses the
 * raw r5.  Every path then makes sure the halfword at 0x060C54D8 is
 * non-zero: `mov.w @r4,r3` / `tst r3,r3` / `bf` / else store 1. */
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3536 (*(volatile u16 *)0x060C3536)   /* 0x060C3528 + 14 */
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

void FUN_0602a1ca(s16 index, s16 value)
{
    u16 v;

    *(volatile u8 *)(0x060A16D0 + (s32)index) = (u8)value;

    switch (index) {
    case 0:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFFC) | (u16)value);
        break;
    case 1:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFF3) | ((u16)value << 2));
        break;
    case 2:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFFCF) | ((u16)value << 4));
        break;
    case 3:
        G_060C3568 |= 0x80;
        v = G_060C3536;
        G_060C3536 = (u16)((v & 0xFF3F) | ((u16)value << 6));
        break;
    default:
        break;
    }

    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}
