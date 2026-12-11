/* ROM 0x060BC518 */
// @func 0x060BC518 DECOMPILED
#include "sh2.h"

typedef struct {
    u8 b[6];
} S6_060bc518;

typedef struct {
    u8 a;
    u8 b;
    S6_060bc518 c;
    u32 d;
    u32 e;
} Entry_060bc518;

typedef struct {
    u8 pad0[24];
    s8 flags[60];
    s32 count;
    s32 flag;
    Entry_060bc518 entries[24];
} Ctx_060bc518;

#define G_060C47F8 (*(Ctx_060bc518 * volatile *)0x060C47F8)

extern s32 FUN_060bce5c(u32 *p_output_count);

/* Appends an entry to the table in the work-RAM block pointed to by
   0x060C47F8. Validates the slot flag at +24[idx] and entry count at +84,
   populates the 16-byte entry at +92 + count*16, increments count, and
   notifies FUN_060bce5c. Returns 0 on success, -7 or -8 on failure. */
s32 FUN_060bc518(s32 idx, s32 param1, const S6_060bc518 *pData, u32 param3, u32 param4)
{
    u32 local_cnt;
    s32 count;

    count = G_060C47F8->count;
    if (G_060C47F8->flags[idx] != 1) {
        return -7;
    }
    if (count >= 24) {
        return -8;
    }
    if (G_060C47F8->flag == 0) {
        G_060C47F8->flag = 1;
    }

    G_060C47F8->entries[count].a = idx;
    G_060C47F8->entries[count].b = param1;
    G_060C47F8->entries[count].c = *pData;
    G_060C47F8->entries[count].d = param3;
    G_060C47F8->entries[count].e = param4;

    G_060C47F8->count++;

    FUN_060bce5c(&local_cnt);
    return 0;
}
