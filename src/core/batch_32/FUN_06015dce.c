/* ROM 0x06015DCE */
// @func 0x06015DCE DECOMPILED
#include "sh2.h"

/*
 * Maps a pair of signed-byte inputs (first_selector, second_selector)
 * through a cross-reference lookup table, producing two output values.
 * The first output is returned in r5; the second overwrites r5 before return.
 */
s32 FUN_06015dce(s32 first_selector, s32 second_selector)
{
    s32 default_val;
    s32 zero_val;
    s32 first_ext;
    s32 second_ext;
    s32 result;
    s32 temp;
    s32 out_first;
    s32 out_second;

    default_val = 1;
    zero_val = 0;
    first_ext = (s8)first_selector;
    second_ext = (s8)second_selector;

    /* First switch on first_selector to determine out_first */
    switch (first_ext) {
    case 0:
        switch (second_ext) {
        case 6: case 2: case 7:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 6:
        switch (second_ext) {
        case 2: case 7: case 1:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 2:
        switch (second_ext) {
        case 7: case 1: case 5:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 7:
        switch (second_ext) {
        case 1: case 5: case 3:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 1:
        switch (second_ext) {
        case 5: case 3: case 4:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 5:
        switch (second_ext) {
        case 3: case 4:
        case 0:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 3:
        switch (second_ext) {
        case 4:
        case 0: case 6:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 4:
        switch (second_ext) {
        case 0: case 6:
            out_first = default_val;
            break;
        default:
            if (second_ext != 2) {
                out_first = zero_val;
            } else {
                out_first = default_val;
            }
            break;
        }
        break;
    default:
        out_first = zero_val;
        break;
    }

    /* Compute out_second based on whether out_first and second_ext are nonzero */
    first_ext = out_first;
    second_ext = second_ext;

    if (out_first != 0) {
        out_second = zero_val;
    } else if (second_ext != 0) {
        out_second = zero_val;
    } else {
        out_second = default_val;
    }

    /* Second switch on first_selector to determine result */
    switch (first_ext) {
    case 0:
        result = 6;
        break;
    case 6:
        result = 2;
        break;
    case 2:
        result = 7;
        break;
    case 7:
        result = default_val;
        break;
    case 1:
        result = 5;
        break;
    case 5:
        result = 3;
        break;
    case 3:
        result = 4;
        break;
    case 4:
        result = zero_val;
        break;
    default:
        result = 6;
        break;
    }

    /* Third switch on first_selector to determine final result */
    if (out_second != 0) {
        switch (first_ext) {
        case 0:
            result = 4;
            break;
        case 6:
            result = zero_val;
            break;
        case 2:
            result = 6;
            break;
        case 7:
            result = 2;
            break;
        case 1:
            result = 7;
            break;
        case 5:
            result = default_val;
            break;
        case 3:
            result = 5;
            break;
        case 4:
            result = 3;
            break;
        default:
            break;
        }
    }

    return result;
}
