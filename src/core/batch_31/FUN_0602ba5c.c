/* ROM 0x0602BA5C */
// @func 0x0602BA5C DECOMPILED
#include "sh2.h"

/* Indexes a byte map with a scaled coordinate pair and returns the pointer the
 * byte points at.
 *   x = (s16)arg1, y = (s16)arg2, i = (s16)arg3 (`exts.w` on r4/r5/r6).
 *   row_base = *(u32 *)0x060A4808 (pool 0x0602BB6C, loaded before the mode
 *   switch) and entry = *(u32 *)(0x060A480C + i * 4) (pool 0x0602BB70 plus
 *   `shll2 r6`).
 *   The halfword mode at 0x060BFBD0 (pool 0x0602BB74) selects the column
 *   scale: 0 -> 0x80, 1 -> 0x100, 2 -> 64; any other value leaves r6 at
 *   i * 4, i.e. the scale is the entry index in bytes.
 *   y is then divided by 16 the way the compiler does for signed values
 *   (`cmp/pz` + `add #15` + four `shar`), multiplied by the scale with
 *   `mul.l` (low half through macl), and x/16 is added.  The resulting byte
 *   offset is applied to row_base (`mov.b @(r0,r7)` sign-extends, `extu.b`
 *   turns it back into an index) and i*... the byte is used as a word index
 *   into the entry: the long found there is stored at 0x0609D130 (pool
 *   0x0602BB78) and also returned (`mov r4,r0`). */
#define G_060A4808 (*(u32 *)0x060A4808)
#define G_060A480C (*(u32 *)0x060A480C)
#define G_060BFBD0 (*(u16 *)0x060BFBD0)
#define G_0609D130 (*(u32 *)0x0609D130)

u32 FUN_0602ba5c(u32 a, u32 b, u32 c)
{
    s16 x = (s16)a;
    s16 y = (s16)b;
    s32 i = (s16)c;
    u8 *row = (u8 *)G_060A4808;
    u32 entry = *(u32 *)(0x060A480Cu + ((u32)i << 2));
    s32 scale;
    s32 off;
    u32 v;

    switch (G_060BFBD0) {
    case 0:
        scale = 0x80;
        break;
    case 1:
        scale = 0x100;
        break;
    case 2:
        scale = 64;
        break;
    default:
        scale = (s32)((u32)i << 2);
        break;
    }

    if (y < 0)
        y = (s16)(y + 15);
    y = (s16)(y >> 4);

    off = (s32)((u32)scale * (u32)y);

    if (x < 0)
        x = (s16)(x + 15);
    x = (s16)(x >> 4);

    off += x;

    v = *(u32 *)(entry + (u32)(u8)row[off] * 4);
    G_0609D130 = v;
    return v;
}
