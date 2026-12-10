/* Translation unit tu_06006b20 (0x06006B20..0x06006DA8, 648 bytes)
 *
 * Directory/file table lookup, forwarder thunk, prefix search, event
 * dequeue/dispatch, probe/init wrapper, and 5-iteration status poller.
 */
#include "sh2.h"

#define G_0600026C (*(u32 *)0x0600026C)

extern s32 FUN_06056354(const void *a, const void *b);
extern void FUN_06006a50(void);
extern void FUN_06056368(void *dst, const void *src);
extern s32 gfs_name_to_id(const void *name);
extern s32 FUN_060b4724(s32 fid, void *dir_info);
extern s32 FUN_060b47c2(void *dir_info);
extern u32 FUN_0605637c(const u8 *str);
extern s32 mkr_strncmp(const u8 *a, const u8 *b, u32 len);
extern void FUN_060b52c0(s32 *block);
extern u32 FUN_060b285a(u32 *sel);
extern s32 FUN_060b242e(void *buf);

void FUN_06006c9c(void);
u32  FUN_06006cf6(void);
u32  FUN_06006d22(u32 id);

static s32 helper_06006a90(u8 *name, s32 ignore_err)
{
    u8 *cur_name;
    u32 *dir_info;
    s32 res;

    cur_name = (u8 *)0x0608F090;
    if ((s8)*cur_name != 0 && (s8)*name == (s8)*cur_name) {
        if (FUN_06056354(cur_name, name) == 0) {
            return 0;
        }
    }

    FUN_06006a50();
    *(s16 *)0x0608F0A2 = 0;
    FUN_06056368(cur_name, name);

    dir_info = (u32 *)0x06086984;
    dir_info[0] = 1;
    dir_info[2] = 0x06086990;
    dir_info[1] = 0x05A0;

    res = gfs_name_to_id(name);
    if (ignore_err == 0 && res < 0) {
        return res;
    }

    res = FUN_060b4724(res, dir_info);
    if (ignore_err == 0 && res < 0) {
        return res;
    }

    *(s16 *)0x0608F0A2 = (s16)res;
    FUN_06006c9c();
    return FUN_060b47c2(dir_info);
}

/* ROM 0x06006B20 */
// @func 0x06006B20 DECOMPILED
s32 FUN_06006b20(u8 *name)
{
    return helper_06006a90(name, 0);
}

/* ROM 0x06006B28 */
// @func 0x06006B28 DECOMPILED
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
            if (mkr_strncmp(entry_name, name, name_len) == 0) {
                return gfs_name_to_id((const void *)*out_entry);
            }
        }
        entry += 24;
    }

    return -1;
}

/* ROM 0x06006BE2 */
// @func 0x06006BE2 MATCHING
s32 thunk_thunk_FUN_06006b28(u32 *out_entry, const u8 *name)
{
    return FUN_06006b28(out_entry, name);
}

/* ROM 0x06006BE6 */
// @func 0x06006BE6 DECOMPILED
s32 FUN_06006be6(u8 **out_entry, const u8 *name)
{
    u8 *table_hdr;
    s32 count;
    u8 *entry;
    u32 name_len;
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
        if (*field == *name && mkr_strncmp(field, name, name_len) == 0) {
            while (count != 0) {
                count--;
                field = entry + 12;
                if (*field != *name || mkr_strncmp(field, name, name_len) != 0) {
                    return gfs_name_to_id(*out_entry);
                }
                entry += 24;
                *out_entry = field;
            }
            return -1;
        }
    }

    return -1;
}

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Evt_06006c9c;

typedef struct {
    u32 f0;
    u32 f4;
} Sel_06006cf6;

typedef struct {
    u8 b0;
    u8 pad[11];
} Buf_06006d22;

/* ROM 0x06006C9C */
// @func 0x06006C9C DECOMPILED
void FUN_06006c9c(void)
{
    Evt_06006c9c block;

    FUN_060b52c0((s32 *)&block);
    if (block.f8 == 0) {
        return;
    }
    switch (block.f8) {
    case -25:
    case -1:
        if (FUN_06006cf6() == 0) {
            ((void (*)(void))G_0600026C)();
        }
        break;
    case -23:
    case -2:
        ((void (*)(void))G_0600026C)();
        break;
    default:
        ((void (*)(void))G_0600026C)();
        break;
    }
}

/* ROM 0x06006CF6 */
// @func 0x06006CF6 DECOMPILED
u32 FUN_06006cf6(void)
{
    Sel_06006cf6 sel;
    s32 r;

    sel.f0 = 3;
    r = FUN_060b285a(&sel.f0);
    if (r != 0) {
        return 0;
    }
    return FUN_06006d22(1);
}

/* ROM 0x06006D22 */
// @func 0x06006D22 DECOMPILED
u32 FUN_06006d22(u32 id)
{
    Buf_06006d22 buf;
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 r = FUN_060b242e(&buf);

        if (r == -8) {
            continue;
        }
        if (r != 0) {
            return 0;
        }
        if ((u32)(buf.b0 & 15) == id) {
            return 1;
        }
    }
    return 1;
}
