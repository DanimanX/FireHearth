/* Translation unit tu_060b0db8 (0x060B0DB8..0x060B1B94, 3548 bytes) */
#include "sh2.h"

/* MMIO multiply helper: it writes its two operands to 0xFFFFFF00 and returns
 * the product read back from 0xFFFFFF14. */
extern s32 FUN_060b1ba8(s32, s32);
extern s32 FUN_060b1b94(s32, s32);
extern s32 FUN_060b1bc4(s32);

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
    s32 step;
    s32 prev;

    if (n > 0) {
        step = (n > 0x00010000) ? n : 0x00010000;

        do {
            prev = step;
            step = (FUN_060b1ba8(n, step) + step) / 2;
        } while (step >= prev);

        return (u32)prev;
    }

    if (n != 0)
        return 0xFFFF0000u;

    return 0u;
}

/* @func 0x060B0E0A DECOMPILED */
s32 FUN_060b0e0a(s32 width, s32 height)
{
    s32 abs_w;
    s32 abs_h;
    s32 scale;
    s32 tmp;

    abs_w = (width < 0) ? -width : width;
    abs_h = (height < 0) ? -height : height;

    if (abs_w > 0x00010000 || abs_h > 0x00010000) {
        scale = FUN_060b1bc4((abs_w > abs_h) ? abs_w : abs_h);
        abs_w /= scale;
        abs_h /= scale;
        tmp = FUN_060b1b94(abs_w, abs_w);
        tmp += FUN_060b1b94(abs_h, abs_h);
        return (s32)FUN_060b0db8(tmp) * scale;
    } else {
        scale = FUN_060b1ba8(0x00010000, (abs_w > abs_h) ? abs_w : abs_h);
        abs_w = FUN_060b1b94(abs_w, scale);
        abs_h = FUN_060b1b94(abs_h, scale);
        tmp = FUN_060b1b94(abs_w, abs_w);
        tmp += FUN_060b1b94(abs_h, abs_h);
        return FUN_060b1ba8((s32)FUN_060b0db8(tmp), scale);
    }
}
