/* ROM 0x06038E94 */
// @func 0x06038E94 DECOMPILED
#include "sh2.h"

#define G_060A4930 (*(u8 *)0x060A4930)
#define G_060A481C (*(u32 *)0x060A481C)
#define G_060A9018 (*(u32 *)0x060A9018)
#define G_06074798 ((u16 *)0x06074798)
#define G_060A4854 ((u16 *)0x060A4854)
#define G_0600C34E ((void (*)(void))0x0600C34E)
#define G_06058160 ((u8 *)0x06058160)
#define G_06038F6C (*(u16 *)0x06038F6C)

void FUN_06038e94(void)
{
    u32 local_buf[9];
    u32 *saved_ptr;
    u32 *table_base;
    u32 *source_ptr;
    u32 source_word;
    u32 source_word2;
    u32 combined_val;
    u32 combined_val2;
    u32 diff1;
    u32 diff2;
    u32 temp;
    u32 result;
    u32 *ptr_a;
    u32 *ptr_b;
    u32 shift_idx;
    u32 byte_val;
    u32 offset;

    table_base = (u32 *)0x00020000;
    saved_ptr = local_buf;
    local_buf[0] = G_060A9018;
    local_buf[1] = *(u32 *)(0x060A9018 + 4);
    local_buf[2] = G_060A481C;
    local_buf[3] = G_060A481C;
    local_buf[4] = 0;
    local_buf[5] = 0;
    local_buf[6] = 0;
    local_buf[7] = G_060A481C;
    local_buf[8] = G_060A481C;

    temp = (u32)G_060A4930;
    temp = temp << 2;
    source_ptr = (u32 *)((u32)G_06074798 + temp);

    source_word = (u32)*((u16 *)source_ptr);
    source_word = source_word << 16;
    source_word2 = (u32)*((u16 *)((u32)source_ptr + 2));

    combined_val = source_word;
    combined_val2 = source_word2;
    combined_val = combined_val << 16;
    combined_val2 = combined_val2 << 16;

    ptr_a = (u32 *)G_060A481C;
    ptr_b = (u32 *)(ptr_a[7]);

    diff1 = combined_val - ptr_b[7];
    diff2 = combined_val2 - ptr_b[8];

    if ((s32)diff1 >= 0) {
        result = diff1;
    } else {
        result = (u32)ptr_a - combined_val;
    }

    if ((s32)result <= (s32)table_base) {
        if ((s32)diff2 >= 0) {
            result = diff2;
        } else {
            result = (u32)ptr_b - combined_val2;
        }

        if ((s32)result <= (s32)table_base) {
            ptr_a = (u32 *)G_060A481C;
            ptr_b = (u32 *)(*ptr_a);
            ptr_b[7] = source_word;
            ptr_a = (u32 *)G_060A481C;
            ptr_b = (u32 *)(*ptr_a);
            ptr_b[8] = combined_val2;
            *G_060A4854 = 0;
            temp = *G_060A4854;
            temp = temp | 0x00008000;
            *G_060A4854 = (u16)temp;
        } else {
            ptr_a = (u32 *)local_buf;
            ptr_b = (u32 *)(ptr_a[8]);
            result = ptr_b[7];
            G_0600C34E();
            ptr_b = (u32 *)(ptr_a[7]);
            result = (u32)(u16)result;
            result = result + G_06038F6C;
            result = result & 0x0000C000;
            shift_idx = 12;
            while (shift_idx > 0) {
                result = result >> 1;
                shift_idx--;
            }
            byte_val = (u32)G_06058160[result];
            offset = byte_val << 1;
            offset = offset + (u32)(local_buf + 2);
            result = *(u16 *)offset;
            *G_060A4854 = (u16)result;
        }
    }
}
