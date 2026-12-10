/* ROM 0x06039B08 */
// @func 0x06039B08 DECOMPILED
#include "sh2.h"

extern void FUN_060af756(s32 id, s32 mode, u32 attr, s32 w, s32 h, u32 data);

/* Registers 14 sprite/texture entries from the table pointed to by
 * *(u32 *)0x060A4CDC using attribute indices from 0x06074810, recording the
 * base index in *(u16 *)0x060A4CCA and count (14) in *(u16 *)0x060A4CCE. */
void FUN_06039b08(void)
{
    u16 i;
    const u8 *attr_tbl;
    u32 base;
    u32 off;
    u32 entry;
    u32 attr;
    s32 w;
    s32 h;
    u32 data;
    s32 id;

    *(u16 *)0x060A4CCA = *(u16 *)0x060A1432;
    attr_tbl = (const u8 *)0x06074810;

    for (i = 0; i < 14; i++) {
        base = *(u32 *)0x060A4CDC;
        off = *(u32 *)(base + ((u32)i << 2));
        entry = base + (off & ~3u);
        attr = ((((u32)(attr_tbl[i] & 0x3F)) << 4) & 0x03F0) | 0x5000;
        w = (s32)(*(s16 *)(entry + 4));
        h = (s32)(*(s16 *)(entry + 6));
        data = entry + 16 + ((u32)(*(u16 *)(entry + 2)) << 1);
        id = (s32)(*(s16 *)0x060A4CCA) + (s32)i;
        FUN_060af756(id, 0, attr, w, h, data);
        *(u16 *)0x060A1432 += 1;
    }

    *(u16 *)0x060A4CCE = i;
}
