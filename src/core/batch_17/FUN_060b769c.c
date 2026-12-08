/* ROM 0x060B769C */
// @func 0x060B769C DECOMPILED
#include "sh2.h"

/* Appends a node to a per-slot list, keeping the slot index in range first
 * (`if (idx >= *0x060C3BE8) idx = *0x060C3BE8 - 1`).
 *
 * The node comes from the bump pointer at 0x060C3C04 (advanced by 4, then
 * rewound so the node itself is used), is initialised with the word from
 * 0x060C3BEC at +2 and 0xFFFF at +0, and is linked into the slot's chain in
 * the array at 0x060C3C00 (4-byte entries, +0 head index, +2 tail index).
 * A fresh chain head takes the value of the counter at 0x060C3BF8; otherwise
 * the tail entry found through 0x060C3BFC gets it. Both writes store the low
 * word, the counter at 0x060C3BF8 is incremented, and the incremented value
 * is returned (the store of that value is the `rts` delay slot). */
u32 FUN_060b769c(u32 idx)
{
    u32 n = *(vu32 *)0x060C3BE8;
    u16 *node;
    u16 *slot;
    u32 off;
    u32 v;

    if (idx >= n)
        idx = n - 1;

    node = (u16 *)*(vu32 *)0x060C3C04;
    *(vu32 *)0x060C3C04 = (u32)node + 4;

    node[1] = (u16)*(vu32 *)0x060C3BEC;
    node[0] = 0xFFFF;

    off = idx << 2;
    slot = (u16 *)(*(vu32 *)0x060C3C00 + off);

    if (slot[0] == 0xFFFF) {
        v = *(vu32 *)0x060C3BF8;
        slot[0] = (u16)v;
    } else {
        v = *(vu32 *)0x060C3BF8;
        *(u16 *)(*(vu32 *)0x060C3BFC + ((u32)slot[1] << 2)) = (u16)v;
    }

    slot[1] = (u16)v;
    v++;

    *(vu32 *)0x060C3BF8 = v;
    return v;
}
