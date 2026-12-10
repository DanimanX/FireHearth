/* ROM 0x0603BCEC */
// @func 0x0603BCEC DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(s32 x, s32 y, s32 arg3);

/* Copies a 3-entry table of (s16, s16) offsets onto the stack, selects an
 * entry via the byte table at 0x060BFC51 indexed by (*(s8 *)0x060A4CF9 * 10),
 * adds the global coordinates at 0x060A4D3A / 0x060A4D3C, and calls
 * FUN_0603bdbc(x, y, 61). */
void FUN_0603bcec(void)
{
    union {
        u32 w[3];
        s16 h[6];
    } local_tbl;
    u32 *src;
    s8 idx;
    s8 sub_idx;
    s16 *entry;
    s32 x;
    s32 y;

    src = (u32 *)0x060A944C;
    local_tbl.w[0] = src[0];
    local_tbl.w[1] = src[1];
    local_tbl.w[2] = src[2];

    idx = (s8)((*(s8 *)0x060A4CF9) * 10);
    sub_idx = *(s8 *)(0x060BFC51 + (s32)idx);
    entry = &local_tbl.h[(s32)sub_idx << 1];

    y = (s32)(*(s16 *)0x060A4D3C) + (s32)entry[1];
    x = (s32)entry[0] + (s32)(*(s16 *)0x060A4D3A);
    FUN_0603bdbc(x, y, 61);
}
