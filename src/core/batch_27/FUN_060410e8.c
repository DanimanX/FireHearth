/* ROM 0x060410E8 */
// @func 0x060410e8 DECOMPILED
#include "sh2.h"

/* Drains one 160-byte record of the table at 0x060A6968, selected by the low
 * byte of the argument.  The address is built as
 *   (((u8)arg * 5) << 5)          -- `shll2` + add, then `shll2 shll2 shll`
 *   `exts.w` truncates it to 16 bits
 *   0x060A6968 + that offset
 * and the record's first word (`mov.l @r13,r5`) drives the loop; the halfword
 * at +14 is the busy/positive counter.
 *
 *   if (*(u8 *)0x060BFBB8 != 0):
 *       while (r5 != 0 && (s16)*(u16 *)(p+14) > 0) FUN_06005b24(r5);
 *   else:
 *       while (r5 != 0 && (s16)*(u16 *)(p+14) > 0 &&
 *              (~*(u16 *)0x060A13D0 & 0x70) != 0) FUN_06005b24(r5);
 *
 * (`cmp/pl` tests the halfword as positive; `tst #112,r0` runs on the
 * complement of 0x060A13D0 and the `bf` repeats the call while any of bits
 * 4..6 of the complement survive.)  Nothing is returned. */
#define G_060BFBB8 (*(volatile u8 *)0x060BFBB8)
#define G_060A13D0 (*(volatile u16 *)0x060A13D0)

extern void FUN_06005b24(u32 obj);

void FUN_060410e8(u32 arg)
{
    u32 off;
    u8 *p;
    u32 obj;

    off = (u32)(s16)((((u8)arg) * 5) << 5);
    p = (u8 *)(0x060A6968 + off);
    obj = *(volatile u32 *)p;

    if (G_060BFBB8 != 0) {
        while (obj != 0 && (s16)*(volatile u16 *)(p + 14) > 0)
            FUN_06005b24(obj);
    } else {
        while (obj != 0 && (s16)*(volatile u16 *)(p + 14) > 0 &&
               ((u16)~G_060A13D0 & 0x70) != 0)
            FUN_06005b24(obj);
    }
}
