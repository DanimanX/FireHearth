/* ROM 0x060B1E28 */
// @func 0x060B1E28 DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM ((u32 *)0x060B1F08)
#define MASK_0x7FFF0000 ((u32)0x7FFF0000)
#define SCRATCH_ADDR ((u32 *)0xFFFFFF00)
#define BIOS_ONE ((u32)0x00010000)
#define CONST_0x00B40000 ((u32)0x00B40000)
#define CONST_0xFF4C0000 ((u32)0xFF4C0000)

/* Binary search in HIGH_WORK_RAM table, then fixed-point multiply and scale result. */
s32 FUN_060b1e28(s32 arg_r4, s32 arg_r5)
{
    s32 abs_r5;
    s32 abs_r4;
    s32 table_base;
    s32 threshold;
    s32 lo;
    s32 hi;
    s32 mid;
    s32 table_val;
    s32 diff;
    s32 product;
    s32 result;
    s32 i;

    abs_r5 = arg_r5;
    if (abs_r5 < 0)
        abs_r5 = -abs_r5;

    abs_r4 = arg_r4;
    if (abs_r4 < 0)
        abs_r4 = -abs_r4;

    if (abs_r5 < 65) {
        threshold = MASK_0x7FFF0000;
    } else {
        *(u32 *)SCRATCH_ADDR = (u32)abs_r5;
        *(u32 *)(SCRATCH_ADDR + 16) = (s16)(abs_r4 >> 16);
        *(u32 *)(SCRATCH_ADDR + 20) = abs_r4 << 16;
        threshold = *(u32 *)(SCRATCH_ADDR + 20);
    }

    lo = 0;
    hi = 45;

    while (1) {
        mid = lo + hi;
        mid >>= 1;

        table_val = HIGH_WORK_RAM[mid * 8];

        if (threshold > table_val) {
            lo = mid;
        } else {
            hi = mid;
            if (threshold >= HIGH_WORK_RAM[(mid + 1) * 8]) {
                lo = mid + 1;
            } else {
                break;
            }
        }

        if (hi <= lo)
            break;
        hi = lo;
    }

    diff = threshold - HIGH_WORK_RAM[mid * 8];
    product = diff * HIGH_WORK_RAM[mid * 8 + 1];

    result = BIOS_ONE;
    if (product > (s32)BIOS_ONE)
        result = BIOS_ONE;

    result += (mid << 16);
    if (abs_r4 < 0)
        result = -result;

    if (abs_r5 < 0) {
        if (abs_r4 < 0) {
            result = CONST_0xFF4C0000 - result;
        } else {
            result = CONST_0x00B40000 - result;
        }
    }

    return result;
}
