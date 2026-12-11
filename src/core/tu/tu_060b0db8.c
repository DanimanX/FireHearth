/* Translation unit tu_060b0db8 (0x060B0DB8..0x060B1B94, 3548 bytes) */
#include "sh2.h"

/* MMIO multiply helper: it writes its two operands to 0xFFFFFF00 and returns
 * the product read back from 0xFFFFFF14. */
extern s32 FUN_060b1ba8();
extern u32 FUN_060b1b94(u32, u32);
extern u32 FUN_060b1bc4(u32);
extern u32 FUN_06055958(u32);

/* Returns 0 for 0, 0xFFFF0000 for anything negative (pool 0x060B0E34), and
 * otherwise searches for `step` by repeated averaging:
 *
 *   step = (n > 0x10000) ? n : 0x10000;      (pool 0x060B0E30 = 0x00010000)
 *   do {
 *       prev = step;
 *       step = (FUN_060b1ba8(n, step) + step) / 2;    (`addc` + `shar` is the
 *                                                     signed halving idiom)
 *   } while (step >= prev);
 *   return prev;
 *
 * `cmp/pl r13` is the `n > 0` test and `cmp/gt r2,r13` selects the initial
 * step; the `bra` at 0x060B0DD0 carries `mov r13,r14` in its delay slot and the
 * final return is `mov r12,r0` in the second `bra`'s delay slot. */
/* @func 0x060B0DB8 DECOMPILED */
u32 FUN_060b0db8(s32 n)
{
    u32 step;
    u32 prev;

    if (n <= 0)
        return (n == 0) ? 0u : 0xFFFF0000u;

    step = (n > 0x10000) ? (u32)n : 0x10000u;

    do {
        prev = step;
        step = (u32)((FUN_060b1ba8(n, (s32)step) + (s32)step) / 2);
    } while ((s32)step >= (s32)prev);

    return prev;
}

/* @func 0x060B0E0A DECOMPILED */
u32 FUN_060b0e0a(u32 width, u32 height)
{
    u32 abs_width, abs_height;
    u32 max_dim;
    u32 larger, smaller;
    u32 alloc_result;
    u32 result;

    if ((s32)width >= 0)
        abs_width = width;
    else
        abs_width = (u32)(-(s32)width);

    if ((s32)height >= 0)
        abs_height = height;
    else
        abs_height = (u32)(-(s32)height);

    max_dim = 0x00010000;

    if ((s32)abs_width > (s32)max_dim || (s32)abs_height > (s32)max_dim) {
        larger = abs_width > abs_height ? abs_width : abs_height;
        alloc_result = (u32)FUN_060b1ba8(0x00010000);
        FUN_060b1b94(abs_width, alloc_result);
        FUN_060b1b94(abs_height, alloc_result);
        FUN_060b1b94(abs_width, alloc_result);
        FUN_060b1b94(abs_height, alloc_result);
        result = FUN_060b0db8((s32)alloc_result);
        FUN_060b1ba8(alloc_result);
        return result;
    }

    larger = abs_width > abs_height ? abs_width : abs_height;
    smaller = abs_width > abs_height ? abs_height : abs_width;
    alloc_result = FUN_060b1bc4(larger);
    FUN_060b1b94(smaller, alloc_result);
    FUN_060b1b94(larger, alloc_result);
    result = FUN_060b0db8((s32)alloc_result);
    return result * larger;
}
