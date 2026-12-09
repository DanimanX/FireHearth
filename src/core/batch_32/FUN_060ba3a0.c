/* ROM 0x060BA3A0 */
// @func 0x060BA3A0 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4b4(u32 *p);
extern u32 FUN_060ba708(u32 *p);
extern u32 FUN_060baa2e(u32 *p, u32 *arg);

/* Iterates over entries, conditionally processes them, and sets a flag byte. */
u32 FUN_060ba3a0(u32 *base, u32 *entry_list, s32 count)
{
    u32 local_buf[12];
    u32 *current_entry;
    u32 result;
    s32 i;
    u8 flag_byte;

    FUN_060ba4b4(local_buf);

    i = 0;
    if (count <= 0) {
        goto done;
    }

    do {
        current_entry = local_buf + 1;
        result = FUN_060ba708(current_entry);

        if (result != 0) {
            goto next_iteration;
        }

        flag_byte = *(u8 *)((u8 *)(current_entry + 1) + 8);
        if (flag_byte == 0) {
            FUN_060baa2e(local_buf + 1, entry_list);
            entry_list += 3;
            count--;
            i++;
        }

next_iteration:
        ;
    } while (count > 0);

done:
    entry_list -= 3;
    flag_byte = *(u8 *)((u8 *)entry_list + 11);
    flag_byte |= 1;
    *(u8 *)((u8 *)entry_list + 11) = flag_byte;

    return i;
}
