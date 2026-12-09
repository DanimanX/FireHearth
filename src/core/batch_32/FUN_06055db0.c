/* ROM 0x06055DB0 */
// @func 0x06055DB0 DECOMPILED
#include "sh2.h"

#define G_06055D90 (*(u32 *)0x06055D90)

/* Jump table at 0x06055DDA: 8 entries, each a shift-left-by-N routine */
typedef u32 (*ShiftFunc)(u32);
#define JUMP_TABLE ((ShiftFunc *)0x06055DDA)

/* Shift left by 0 (identity) */
u32 shift_left_0(u32 val)
{
    return val;
}

/* Shift left by 1 */
u32 shift_left_1(u32 val)
{
    return val << 1;
}

/* Shift left by 2 */
u32 shift_left_2(u32 val)
{
    return val << 2;
}

/* Shift left by 3 */
u32 shift_left_3(u32 val)
{
    return val << 3;
}

/* Shift left by 4 */
u32 shift_left_4(u32 val)
{
    return val << 4;
}

/* Shift left by 5 */
u32 shift_left_5(u32 val)
{
    return val << 5;
}

/* Shift left by 6 */
u32 shift_left_6(u32 val)
{
    return val << 6;
}

/* Shift left by 7 */
u32 shift_left_7(u32 val)
{
    return val << 7;
}

/* Rotate right by (val & 15) */
u32 rotate_right_4(u32 val)
{
    u32 count = val & 0xF;
    val = (val >> count) | (val << (32 - count));
    return val;
}

/* Rotate right by (val & 7) */
u32 rotate_right_3(u32 val)
{
    u32 count = val & 0x7;
    val = (val >> count) | (val << (32 - count));
    return val;
}

/* Rotate right by (val & 3) */
u32 rotate_right_2(u32 val)
{
    u32 count = val & 0x3;
    val = (val >> count) | (val << (32 - count));
    return val;
}

/*
 * Dispatches to a shift-left-by-N routine based on the index in index.
 * If index is negative or >= 32, returns 0.
 * Otherwise, loads a byte from a lookup table at G_06055D90 + index,
 * uses that byte as an index into the jump table, and tail-calls the result.
 */
u32 FUN_06055db0(u32 index)
{
    u32 shift_amount;
    ShiftFunc target;

    if ((s32)index < 0) {
        return 0;
    }
    if (index >= 32) {
        return 0;
    }

    shift_amount = *(u8 *)(G_06055D90 + index);
    target = JUMP_TABLE[shift_amount];
    return target(index);
}
