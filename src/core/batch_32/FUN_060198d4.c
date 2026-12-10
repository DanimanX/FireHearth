/* ROM 0x060198D4 */
// @func 0x060198D4 DECOMPILED
#include "sh2.h"

#define G_060A481C (*(u32 *)0x060A481C)
#define G_060A1458 (*(u32 *)0x060A1458)
#define G_060A4840 (*(u32 *)0x060A4840)
#define G_00A00000 (*(u32 *)0x00A00000)
#define G_00008000 (*(u32 *)0x00008000)
#define G_00A0FFFF (*(u32 *)0x00A0FFFF)
#define G_FF880000 (*(u32 *)0xFF880000)
#define G_00780000 (*(u32 *)0x00780000)

/* Validates and clamps memory range descriptors for two regions,
   setting error flags when bounds are violated. */
void FUN_060198d4(void)
{
    u32 *region_a_base;
    u32 *region_b_base;
    u32 *device_table;
    s32 region_a_start;
    s32 region_a_end;
    s32 region_b_start;
    s32 region_b_end;
    s32 region_a_size;
    s32 region_b_size;
    s32 region_a_offset;
    s32 region_b_offset;
    s32 abs_a_offset;
    s32 abs_b_offset;
    s32 computed_addr;
    s32 clamped_val;
    s32 temp;
    s32 flag;
    s32 is_valid;
    s32 check_val;
    s32 limit;
    s32 base;
    s32 result;

    device_table = (u32 *)G_060A4840;
    region_b_base = (u32 *)G_060A1458;
    region_a_base = (u32 *)G_060A481C;

    is_valid = (s8)device_table[1];

    if (is_valid < 0) {
        region_a_start = (s32)((u32 *)device_table)[4];
        region_a_end = (s32)((u32 *)device_table)[8];
    } else {
        region_a_start = (s32)region_a_base[7];
        region_a_end = (s32)region_a_base[8];
    }

    base = (s32)region_b_base[0];
    region_a_size = region_a_end - region_a_start;

    if (is_valid == 0) {
        clamped_val = (s32)0xFF600000 + region_a_size;
    } else {
        if ((s32)((s32)0xFF600000 + region_a_size) >= 0) {
            clamped_val = (s32)0xFF600000 + region_a_size;
        } else {
            clamped_val = (s32)G_00A00000 - region_a_size;
        }
    }

    /* Validate region_a_end against clamped value */
    temp = (s32)((u32 *)device_table)[12];
    if ((s32)temp > clamped_val) {
        check_val = (s32)temp;
        if (check_val != 0) {
            ((u8 *)device_table)[2] = 1;
        }
    } else {
        ((u8 *)device_table)[2] = 1;
    }

    /* Validate region_a_start against screen boundary */
    computed_addr = (s32)G_00008000 + region_a_size;
    computed_addr = (s32)(s16)(computed_addr >> 16);
    limit = (s32)G_00A0FFFF;

    if ((s32)limit > computed_addr) {
        clamped_val = (s32)0xFF600000 + region_a_size;
    } else {
        if ((s32)limit >= computed_addr) {
            is_valid = (s8)device_table[1];
            clamped_val = (s32)0xFF600000 + region_a_size;
        }
    }

    if (is_valid != 0) {
        if (clamped_val != 0) {
            ((u8 *)device_table)[2] = 1;
        }
    }

    /* Process region B */
    region_b_offset = 0;
    region_b_end = 0;
    region_b_start = (s32)((u32 *)region_b_base)[4];
    region_b_size = region_b_end - region_b_start;

    if (is_valid == 0) {
        clamped_val = (s32)G_FF880000 + region_b_size;
    } else {
        if ((s32)((s32)G_FF880000 + region_b_size) >= 0) {
            clamped_val = (s32)G_FF880000 + region_b_size;
        } else {
            clamped_val = (s32)G_00780000 - region_b_size;
        }
    }

    /* Validate region_b_end against clamped value */
    temp = (s32)((u32 *)device_table)[16];
    if ((s32)temp > clamped_val) {
        check_val = (s32)temp;
        if (check_val != 0) {
            ((u8 *)device_table)[3] = 1;
        }
    } else {
        ((u8 *)device_table)[3] = 1;
    }

    /* Validate region_b_start against screen boundary */
    limit = 120;
    computed_addr = (s32)G_00008000 + region_b_size;
    computed_addr = (s32)(s16)(computed_addr >> 16);

    if ((s32)limit > computed_addr) {
        limit = 120;
        region_b_offset = clamped_val;
    } else {
        if ((s32)limit >= computed_addr) {
            is_valid = (s8)device_table[1];
            region_b_offset = clamped_val;
        }
    }

    if (is_valid != 0) {
        if (region_b_offset != 0) {
            ((u8 *)device_table)[3] = 1;
        }
    }

    /* Store results or set error based on validity */
    if ((s8)device_table[0] == 0) {
        region_b_base[2] = (u32)clamped_val;
        region_b_base[3] = (u32)region_b_offset;
    } else {
        /* Compute absolute offset for region A */
        if (clamped_val >= 0) {
            abs_a_offset = clamped_val;
        } else {
            abs_a_offset = -clamped_val;
        }

        temp = (s32)((u32 *)device_table)[12];
        if ((s32)temp > abs_a_offset) {
            if (clamped_val >= 0) {
                result = (s32)((u32 *)device_table)[12];
            } else {
                result = -((s32)((u32 *)device_table)[12]);
            }
            region_b_base[2] = (u32)result;
            computed_addr = (s32)region_b_base[0] + (s32)result;

            if ((s32)((u32 *)region_b_base)[16] > computed_addr) {
                check_val = (s32)((u32 *)region_b_base)[24];
                if ((s32)check_val >= computed_addr) {
                    ((u8 *)device_table)[2] = 1;
                }
            } else {
                ((u8 *)device_table)[2] = 1;
            }
        } else {
            region_b_base[2] = (u32)clamped_val;
        }

        /* Compute absolute offset for region B */
        if (region_b_offset >= 0) {
            abs_b_offset = region_b_offset;
        } else {
            abs_b_offset = -region_b_offset;
        }

        temp = (s32)((u32 *)device_table)[16];
        if ((s32)temp > abs_b_offset) {
            if (region_b_offset >= 0) {
                result = (s32)((u32 *)device_table)[16];
            } else {
                result = -((s32)((u32 *)device_table)[16]);
            }
            region_b_base[3] = (u32)result;
            computed_addr = (s32)region_b_base[0] + (s32)result;

            if ((s32)((u32 *)region_b_base)[16] > computed_addr) {
                check_val = (s32)((u32 *)region_b_base)[24];
                if ((s32)check_val >= computed_addr) {
                    ((u8 *)device_table)[3] = 1;
                }
            } else {
                ((u8 *)device_table)[3] = 1;
            }
        } else {
            region_b_base[3] = (u32)region_b_offset;
        }
    }
}
