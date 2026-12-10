/* ROM 0x06006BE6 */
// @func 0x06006BE6 DECOMPILED
#include "sh2.h"

extern s32 FUN_0605637c(const u8 *str);
extern s32 FUN_0605638c(const u8 *a, const u8 *b, s32 len);
extern s32 FUN_060b4814(u8 *entry);

/* Searches the active 24-byte-stride table (selected by *(s8 *)0x0608F090
 * between 0x06085178 / count at 0x0608F0A0 and 0x06086984 / count at
 * 0x0608F0A2) for the last consecutive entry whose 12-byte name prefix at
 * offset +12 matches `name`, stores its pointer in *out_entry, and returns
 * FUN_060b4814(*out_entry) or -1 if not found / reaches the end of the table. */
s32 FUN_06006be6(u8 **out_entry, const u8 *name)
{
    u8 *table_hdr;
    s32 count;
    u8 *entry;
    s32 name_len;
    u8 *field;

    if (*(volatile s8 *)0x0608F090 == 0) {
        table_hdr = (u8 *)0x06085178;
    } else {
        table_hdr = (u8 *)0x06086984;
    }

    if (*(volatile s8 *)0x0608F090 == 0) {
        count = (s32)(*(volatile s16 *)0x0608F0A0);
    } else {
        count = (s32)(*(volatile s16 *)0x0608F0A2);
    }

    entry = *(u8 **)(table_hdr + 8);
    name_len = FUN_0605637c(name);

    while (count != 0) {
        count--;
        field = entry + 12;
        *out_entry = field;
        entry += 24;
        if (*field == *name && FUN_0605638c(field, name, name_len) == 0) {
            while (count != 0) {
                count--;
                field = entry + 12;
                if (*field != *name || FUN_0605638c(field, name, name_len) != 0) {
                    return FUN_060b4814(*out_entry);
                }
                entry += 24;
                *out_entry = field;
            }
            return -1;
        }
    }

    return -1;
}
