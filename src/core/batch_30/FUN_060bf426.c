/* ROM 0x060BF426 */
// @func 0x060BF426 DECOMPILED
#include "sh2.h"

/* Refreshes an eight-entry byte table at 0x060C54C4 from a RAM table and, if
 * anything changed, calls FUN_060BF39A.
 *   i loop 0..7 (`mov #8,r2` / `cmp/ge r2,r5` / `bf/s`, whose delay slot is
 *   `add #1,r6`):
 *     a = *(u8 *)(0x060C54C4 + i);          (r11 = 0x060C54C4, r6 = base+i)
 *     b = *(u8 *)(*(u32 *)0x25A00404 + 0x25A000A0 + 2*i);
 *         (r14 = 0x25A00404, `mov.l @r14,r1`; r13 = 0x25A000A0; the index is
 *          r3 = i*2 from `shll r3`; r0 also advances by 2 per iteration)
 *     if (a != b) {                          (`cmp/eq` / `bt` skips)
 *         c = *(u8 *)(*(u32 *)0x25A00404 + 0x25A000A0 + 2*i);   (reloaded;
 *             the ROM recomputes the same address from the fresh pointer)
 *         *(u8 *)(0x060C54C4 + i) = c;
 *         flag |= *(u8 *)(0x060C56FC + i);   (r7 advances by 1)
 *     }
 *   flag is truncated with `extu.b`; when non-zero the epilogue pops
 *   pr/r10/r11/r13 and tail-jumps to FUN_060BF39A (`bra`, delay slot pops
 *   r14).  Otherwise it just returns. */
extern void FUN_060bf39a(void);

void FUN_060bf426(void)
{
    u32 i;
    u32 flag = 0;
    u32 base = 0x060C54C4;

    for (i = 0; i < 8; i++) {
        u8 a = *(u8 *)(base + i);
        u8 b = *(u8 *)(*(u32 *)0x25A00404 + 0x25A000A0 + 2 * i);

        if (a != b) {
            u8 c = *(u8 *)(*(u32 *)0x25A00404 + 0x25A000A0 + 2 * i);

            *(u8 *)(base + i) = c;
            flag = flag | *(u8 *)(0x060C56FC + i);
        }
    }

    if ((u8)flag != 0)
        FUN_060bf39a();
}
