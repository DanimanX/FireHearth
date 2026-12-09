/* ROM 0x06027150 */
// @func 0x06027150 DECOMPILED
#include "sh2.h"

/*
 * Decodes a 32-bit packed descriptor word into a mode index, a shift amount,
 * and a mask.  The descriptor is split into five 5-bit fields:
 *
 *   bits 27..31 -> mode index (selects the decode case)
 *   bits 22..26 -> shift amount (cases 1, 3, 6, 8)
 *   bits 17..21 -> shift amount (cases 2, 4)
 *   bits 12..16 -> shift amount (cases 5, 7)
 *   bits  0..11 -> mask
 *
 * The mode index is also used as the return selector:
 *   0 -> return shift amount
 *   1 -> return mask
 *   else -> return decoded value
 */
u32 FUN_06027150(u32 descriptor, u32 return_selector)
{
    u32 upper_bits;
    u32 mode_index;
    u32 decoded_value;
    u32 shift_amount;
    u32 mask;

    /* bits 22..26: shift amount for cases 1, 3, 6, 8 */
    shift_amount = (descriptor >> 22) & 0x1F;

    /* bits 27..31: mode index */
    mode_index = (descriptor >> 27) & 0x1F;

    switch (mode_index)
    {
    case 0:
        decoded_value = 0;
        mask = 0x8000;
        break;

    case 1:
    case 3:
        /* bits 22..26: shift amount; bits 0..11: mask */
        decoded_value = shift_amount;
        mask = descriptor & 0x8000;
        break;

    case 2:
    case 4:
        /* bits 17..21: shift amount; bits 0..11: mask */
        decoded_value = descriptor;
        mask = descriptor & 0x8000;
        break;

    case 5:
    case 7:
        /* bits 12..14: shift amount; bits 0..11: mask */
        decoded_value = 3 & (descriptor >> 12);
        mask = (descriptor & 0x8000) >> 2;
        break;

    case 6:
    case 8:
        /* bits 22..26: shift amount; bits 0..11: mask */
        decoded_value = shift_amount | (3 & descriptor);
        mask = (descriptor & 0x8000) >> 2;
        break;

    default:
        decoded_value = 0;
        mask = 0;
        break;
    }

    if (return_selector == 0)
        return decoded_value;
    if (return_selector == 1)
        return mask;
    return descriptor;
}
