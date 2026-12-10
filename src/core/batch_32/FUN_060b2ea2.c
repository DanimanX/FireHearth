/* ROM 0x060B2EA2 */
// @func 0x060B2EA2 DECOMPILED
#include "sh2.h"

extern u32 __get_sr(void);
extern void __set_sr(u32 v);
extern u32 FUN_060b391e(void);

#define G_060B2F3C (*(u16 *)0x060B2F3C)
#define G_060B2F3E (*(u16 *)0x060B2F3E)
#define G_060B2F40 (*(u32 *)0x060B2F40)

/* Reads SR, extracts bits 4-7 (shifted to 0-3) as the saved interrupt mask,
   then sets SR with mask bits forced to 0xF and the rest from G_060B2F3C | 0xF0.
   Calls FUN_060b391e. If the result is zero, writes the four byte arguments
   into HIGH_WORK_RAM at offsets 2-5 and a 16-bit value at offset 0, then
   restores SR with the original mask. Returns 0 on that path.
   If the result is non-zero, restores SR with the original mask and returns 1. */
u32 FUN_060b2ea2(u32 arg4, u32 arg5, u32 arg6, u32 arg7)
{
    u32 sr_value;
    u32 saved_mask;
    u32 new_sr;
    u32 result;
    u8 *work_ram;
    u8 byte_arg4;
    u8 byte_arg5;
    u8 byte_arg6;
    u8 byte_arg7;
    u16 word_val;

    byte_arg4 = (u8)arg4;
    byte_arg5 = (u8)arg5;
    byte_arg6 = (u8)arg6;
    byte_arg7 = (u8)arg7;

    sr_value = __get_sr();
    saved_mask = (sr_value >> 4) & 0xF;

    new_sr = (sr_value & G_060B2F3C) | 0xF0;
    __set_sr(new_sr);

    result = FUN_060b391e();
    result = (u8)result;

    if (result == 0) {
        work_ram = (u8 *)G_060B2F40;
        work_ram[2] = byte_arg4;
        work_ram[3] = byte_arg5;
        work_ram[4] = byte_arg6;
        work_ram[5] = byte_arg7;
        word_val = G_060B2F3E;
        *(u16 *)&work_ram[0] = word_val;

        new_sr = (sr_value & G_060B2F3C) | (saved_mask << 4);
        __set_sr(new_sr);
        return 0;
    }

    new_sr = (sr_value & G_060B2F3C) | (saved_mask << 4);
    __set_sr(new_sr);
    return 1;
}
