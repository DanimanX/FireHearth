/* ROM 0x0600C05C */
// @func 0x0600C05C DECOMPILED
#include "sh2.h"

#define G_0600C110 (*(u16 *)0x0600C110)
#define G_0600C112 (*(u16 *)0x0600C112)
#define G_0600C114 (*(u16 *)0x0600C114)
#define G_0600C116 (*(u16 *)0x0600C116)
#define G_0600C118 (*(u16 *)0x0600C118)
#define G_0600C11A (*(u16 *)0x0600C11A)
#define G_0600C11C (*(u16 *)0x0600C11C)
#define G_0600C120 (*(u32 *)0x0600C120)
#define G_0600C124 (*(u32 *)0x0600C124)

/* Checks a condition byte and a type byte at offsets in a struct,
   then computes and returns a value based on pointer arithmetic. */
u32 FUN_0600c05c(u32 *struct_base)
{
    u8 byte_at_76;
    u8 condition_byte;
    u8 type_byte;
    u32 result;
    u32 *high_work_ram;
    u32 diff;
    s32 computed;

    byte_at_76 = *(u8 *)((u8 *)struct_base + 76);
    condition_byte = *(u8 *)((u8 *)struct_base + 141);

    if (condition_byte == 0) {
        goto check_type;
    }

    if (byte_at_76 == 1) {
        return G_0600C110;
    }
    return 1;

check_type:
    type_byte = *(u8 *)(G_0600C112 + (u32)struct_base);

    if (type_byte != 2) {
        if (byte_at_76 == 1) {
            goto return_11a;
        }
        return 0;
    }

    if (type_byte == 1) {
        if (byte_at_76 == 1) {
            goto return_11c;
        }
        return G_0600C110;
    }

    /* type_byte == 2 */
    {
        u32 ptr_field;

        ptr_field = *(u32 *)(G_0600C114 + (u32)struct_base);
        if (ptr_field != 0) {
            return ptr_field;
        }

        high_work_ram = *(u32 **)G_0600C124;
        diff = *(u32 *)((u32)struct_base + 12) - (u32)high_work_ram;
        diff = diff + G_0600C120;
        computed = (s32)(diff >> 16);
        computed = computed + (s16)G_0600C116;
        computed = computed + (s16)*(s16 *)((u8 *)struct_base + G_0600C118);

        if (computed >= 0) {
            if (byte_at_76 == 1) {
                goto return_11a;
            }
            return 0;
        }

        if ((u32)computed > (u32)G_0600C110) {
            if (byte_at_76 == 1) {
                goto return_11c;
            }
        } else {
            if (byte_at_76 == 1) {
                computed = computed + (s32)G_0600C11A;
            }
        }
        return (u32)computed;
    }

return_11a:
    return G_0600C11A;

return_11c:
    return G_0600C11C;
}
