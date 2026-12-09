/* ROM 0x060B752C */
// @func 0x060B752C DECOMPILED
#include "sh2.h"

#define G_060B75DE (*(u16 *)0x060B75DE)
#define G_060B7692 (*(u16 *)0x060B7692)
#define G_060B7694 (*(u32 *)0x060B7694)
#define G_060B7698 (*(u32 *)0x060B7698)

/* Applies bitwise set/clear/none operations from source_mask and dest_mask
   onto individual bytes of a register struct pointed to by reg_ptr.
   For each byte offset, if a bit is set in source_mask the corresponding
   bit from value is OR'd in; if set in dest_mask the bit is AND'd with
   the inverse (cleared); if neither, the byte is unchanged. */
void FUN_060b752c(u32 source_mask, u32 dest_mask, u32 value, u8 *reg_ptr)
{
    u8 value_low = (u8)(value & 0xFF);
    u8 current_byte;
    u8 result;

    /* Byte offset 3: mask bits 0x0004 (source) / 0x0004 (dest) */
    if ((source_mask & 0x0004) || (source_mask & 0x0002)) {
        /* source_mask has bit 2 or bit 1 set -> OR path */
        if ((dest_mask & 0x0004) || (dest_mask & 0x0002)) {
            /* dest_mask also has bit 2 or bit 1 -> AND path */
            current_byte = reg_ptr[3];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[3];
            result = current_byte | value_low;
        }
        reg_ptr[3] = result;
    } else if ((dest_mask & 0x0004) || (dest_mask & 0x0002)) {
        /* dest_mask has bit 2 or bit 1 -> AND path */
        current_byte = reg_ptr[3];
        result = current_byte & value_low;
        reg_ptr[3] = result;
    }

    /* Byte offset 0: mask bits 0x0008 (source) / 0x0008 (dest), with extended mask 0x8000 */
    if ((source_mask & 0x0008) || ((source_mask & 0x8000) && (G_060B75DE & source_mask))) {
        if ((dest_mask & 0x0008) || ((dest_mask & 0x8000) && (G_060B75DE & dest_mask))) {
            current_byte = reg_ptr[0];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[0];
            result = current_byte | value_low;
        }
        reg_ptr[0] = result;
    } else if ((dest_mask & 0x0008) || ((dest_mask & 0x8000) && (G_060B75DE & dest_mask))) {
        current_byte = reg_ptr[0];
        result = current_byte & value_low;
        reg_ptr[0] = result;
    }

    /* Byte offset 3: mask bits 0x0010 (source) / 0x0010 (dest) */
    if ((source_mask & 0x0010) || (dest_mask & 0x0010)) {
        if (dest_mask & 0x0010) {
            current_byte = reg_ptr[3];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[3];
            result = current_byte | value_low;
        }
        reg_ptr[3] = result;
    }

    /* Byte offset 2: mask bits 0x0020 (source) / 0x0020 (dest) */
    if ((source_mask & 0x0020) || (dest_mask & 0x0020)) {
        if (dest_mask & 0x0020) {
            current_byte = reg_ptr[2];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[2];
            result = current_byte | value_low;
        }
        reg_ptr[2] = result;
    }

    /* Byte offset 5: mask bits 0x0001 (source) / 0x0001 (dest) */
    if ((source_mask & 0x0001) || (dest_mask & 0x0001)) {
        if (dest_mask & 0x0001) {
            current_byte = reg_ptr[5];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[5];
            result = current_byte | value_low;
        }
        reg_ptr[5] = result;
    }

    /* Byte offset 4: mask bits from G_060B7692 (source) / G_060B7692 (dest) */
    if ((source_mask & G_060B7692) || (dest_mask & G_060B7692)) {
        if (dest_mask & G_060B7692) {
            current_byte = reg_ptr[4];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[4];
            result = current_byte | value_low;
        }
        reg_ptr[4] = result;
    }

    /* Byte offset 7: mask bits from G_060B7694 (0x00010000) (source) / G_060B7694 (dest) */
    if ((source_mask & G_060B7694) || (dest_mask & G_060B7694)) {
        if (dest_mask & G_060B7694) {
            current_byte = reg_ptr[7];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[7];
            result = current_byte | value_low;
        }
        reg_ptr[7] = result;
    }

    /* Byte offset 6: mask bits from G_060B7698 (0x00020000) (source) / G_060B7698 (dest) */
    if ((source_mask & G_060B7698) || (dest_mask & G_060B7698)) {
        if (dest_mask & G_060B7698) {
            current_byte = reg_ptr[6];
            result = current_byte & value_low;
        } else {
            current_byte = reg_ptr[6];
            result = current_byte | value_low;
        }
        reg_ptr[6] = result;
    }
}
