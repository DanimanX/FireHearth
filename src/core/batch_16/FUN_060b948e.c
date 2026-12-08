/* ROM 0x060B948E */
// @func 0x060B948E DECOMPILED
#include "sh2.h"

/* Validates the next entry of a walker described by the object reached through
 * r4.  Register flow:
 *   r5 = *(u32 *)r4            (the walker structure)
 *   mov.w 0x060B94B2 (16-bit) = 0x0140 -> r0; `mov.l @(r0,r5),r7` = the table
 *     base at +320, r4 becomes r5 + 52 (the sub-structure the rest uses)
 *   `mov #64,r0` / `mov.l @(r0,r4),r0` = dword at +116; non-zero -> return 0
 *   r6 = *(u32 *)(r4 + 12); r3 = *(u32 *)(r7 + 60); r6 += 1;
 *     r6 >= r3 -> return 0 (`cmp/hs` + `bf`)
 *   entry = r7 + 64 + r6 * 16 (`shll2` twice), giving r2, r6 and r1 = the
 *     entry's three dwords; r7 = *(u32 *)(r4 + 20) + r2 (delay slot `add r2,r7`)
 *   pool[0x060B954C] = 0x80000000 tests r1: bit set -> return 0 (`bt/s` loads
 *     r5 = 1 when the bit is clear, `bra` loads r5 = 0 when it is set, and
 *     `tst r5,r5` returns 0 for the set case)
 *   r1 == -1 -> return 0 (`cmp/eq #-1`)
 *   r7 += r6; r7 > *(u32 *)(r4 + 72) -> return 0, else 1
 * r0 is set on all four exits, so the result is a 32-bit int. */
u32 FUN_060b948e(u32 obj)
{
    u32 p;
    u32 base;
    u32 limit;
    u32 n;
    u32 a;
    u32 b;
    u32 c;
    u32 sum;
    u32 *e;

    p = *(u32 *)obj;
    base = sh2_rd32(p + sh2_rd16(0x060B94B2));
    obj = p + 52;

    if (sh2_rd32(obj + 64) != 0)
        return 0;

    n = sh2_rd32(obj + 12) + 1;
    if (n >= sh2_rd32(base + 60))
        return 0;

    e = (u32 *)(base + 64 + n * 16);
    a = e[0];
    b = e[1];
    c = e[2];

    sum = sh2_rd32(obj + 20) + a;
    if ((c & 0x80000000u) != 0)
        return 0;
    if (c == 0xFFFFFFFFu)
        return 0;

    sum += b;
    limit = sh2_rd32(obj + 72);
    if (sum > limit)
        return 0;

    return 1;
}
