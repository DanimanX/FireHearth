/* ROM 0x060B752C */
// @func 0x060B752C DECOMPILED
#include "sh2.h"

/* Updates selected bytes of an 8-byte register array pointed to by reg_ptr.
   For each bit/group in enable_mask (r5), if the corresponding bit in set_mask
   (r4) is non-zero the byte is OR'd with or_val (r7); otherwise it is AND'd
   with and_val (stack arg 5). */
void FUN_060b752c(u32 set_mask, u32 enable_mask, u8 *reg_ptr, u8 or_val, u8 and_val)
{
    if ((enable_mask & 0x0004) || (enable_mask & 0x0002)) {
        reg_ptr[1] = ((set_mask & 0x0004) || (set_mask & 0x0002))
            ? (u8)(reg_ptr[1] | or_val)
            : (u8)(reg_ptr[1] & and_val);
    }

    if ((enable_mask & 0x0008) || (enable_mask & 0x0080)) {
        reg_ptr[0] = ((set_mask & 0x0008) || (set_mask & 0x0080))
            ? (u8)(reg_ptr[0] | or_val)
            : (u8)(reg_ptr[0] & and_val);
    }

    if (enable_mask & 0x0010) {
        reg_ptr[3] = (set_mask & 0x0010)
            ? (u8)(reg_ptr[3] | or_val)
            : (u8)(reg_ptr[3] & and_val);
    }

    if (enable_mask & 0x0020) {
        reg_ptr[2] = (set_mask & 0x0020)
            ? (u8)(reg_ptr[2] | or_val)
            : (u8)(reg_ptr[2] & and_val);
    }

    if (enable_mask & 0x0001) {
        reg_ptr[5] = (set_mask & 0x0001)
            ? (u8)(reg_ptr[5] | or_val)
            : (u8)(reg_ptr[5] & and_val);
    }

    if (enable_mask & 0x0100) {
        reg_ptr[4] = (set_mask & 0x0100)
            ? (u8)(reg_ptr[4] | or_val)
            : (u8)(reg_ptr[4] & and_val);
    }

    if (enable_mask & 0x00010000) {
        reg_ptr[7] = (set_mask & 0x00010000)
            ? (u8)(reg_ptr[7] | or_val)
            : (u8)(reg_ptr[7] & and_val);
    }

    if (enable_mask & 0x00020000) {
        reg_ptr[6] = (set_mask & 0x00020000)
            ? (u8)(reg_ptr[6] | or_val)
            : (u8)(reg_ptr[6] & and_val);
    }
}
