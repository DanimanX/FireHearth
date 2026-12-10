/* ROM 0x060391BE */
// @func 0x060391BE DECOMPILED
#include "sh2.h"

/* Dispatches on the byte state at 0x060A4931 (0..11) and the 16-bit parameter
 * at 0x060A173C to populate a pair of 16-bit values at 0x060A47DA and
 * 0x060A47DC. */
void FUN_060391be(void)
{
    volatile s16 *out;
    s16 param;
    u32 state;

    out = (volatile s16 *)0x060A47DA;
    param = *(volatile s16 *)0x060A173C;
    state = (u32)(s32)(*(volatile s8 *)0x060A4931);

    if (state >= 12) {
        return;
    }

    switch (state) {
    case 0:
        out[0] = 9;
        out[1] = 1;
        break;
    case 1:
        switch (param) {
        case 1:
            out[0] = 70;
            out[1] = 192;
            break;
        case 160:
            out[0] = 40;
            out[1] = 1;
            break;
        case 192:
            out[0] = 13;
            out[1] = 1;
            break;
        case 208:
            out[0] = 39;
            out[1] = 7;
            break;
        case 224:
            out[0] = 43;
            out[1] = 5;
            break;
        default:
            break;
        }
        break;
    case 2:
        if (param == 1) {
            out[0] = 9;
            out[1] = 192;
        } else {
            out[0] = 18;
            out[1] = 1;
        }
        break;
    case 3:
        if (param == 1) {
            out[0] = 13;
            out[1] = 160;
        } else {
            out[0] = 43;
            out[1] = 6;
        }
        break;
    case 4:
        out[0] = 26;
        out[1] = 1;
        break;
    case 5:
        switch (param) {
        case 1:
            out[0] = 20;
            out[1] = 176;
            break;
        case 254:
            out[0] = 43;
            out[1] = 4;
            break;
        case 255:
            out[0] = 28;
            out[1] = 1;
            break;
        default:
            break;
        }
        break;
    case 6:
        if (param == 1) {
            out[0] = 26;
            out[1] = 255;
        } else {
            out[0] = 33;
            out[1] = 1;
        }
        break;
    case 7:
        if (param == 1) {
            out[0] = 28;
            out[1] = 208;
        } else {
            out[0] = 35;
            out[1] = 1;
        }
        break;
    case 8:
        if (param == 1) {
            out[0] = 33;
            out[1] = 255;
        } else {
            out[0] = 39;
            out[1] = 1;
        }
        break;
    case 9:
        switch (param) {
        case 1:
            out[0] = 35;
            out[1] = 255;
            break;
        case 6:
            out[0] = 43;
            out[1] = 1;
            break;
        case 7:
            out[0] = 9;
            out[1] = 208;
            break;
        default:
            break;
        }
        break;
    case 10:
        switch (param) {
        case 1:
            out[0] = 39;
            out[1] = 6;
            break;
        case 4:
            out[0] = 26;
            out[1] = 254;
            break;
        case 5:
            out[0] = 9;
            out[1] = 224;
            break;
        case 6:
            out[0] = 18;
            out[1] = 160;
            break;
        default:
            break;
        }
        break;
    case 11:
        out[0] = 9;
        out[1] = 160;
        break;
    default:
        break;
    }
}
