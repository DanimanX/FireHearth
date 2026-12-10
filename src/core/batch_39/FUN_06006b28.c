/* ROM 0x06006B28 */
// @func 0x06006B28 DECOMPILED
#include "sh2.h"

extern u32 FUN_0605637c(const u8 *str);
extern s32 FUN_0605638c(const u8 *a, const u8 *b, u32 len);
extern s32 FUN_060b4814(u32 ptr);

s32 FUN_06006b28(u32 *out_entry, const u8 *name)
{
    u8 *flag_ptr;
    u8 *table_hdr;
    s32 count;
    u8 *entry;
    u32 name_len;
    u8 *entry_name;

    flag_ptr = (u8 *)0x0608F090;
    if (*flag_ptr == 0) {
        table_hdr = (u8 *)0x06085178;
    } else {
        table_hdr = (u8 *)0x06086984;
    }

    if (*flag_ptr == 0) {
        count = *(s16 *)0x0608F0A0;
    } else {
        count = *(s16 *)0x0608F0A2;
    }

    entry = *(u8 **)(table_hdr + 8);
    name_len = FUN_0605637c(name);

    while (count != 0) {
        count--;
        entry_name = entry + 12;
        *out_entry = (u32)entry_name;
        if (*entry_name == *name) {
            if (FUN_0605638c(entry_name, name, name_len) == 0) {
                return FUN_060b4814(*out_entry);
            }
        }
        entry += 24;
    }

    return -1;
}
