/* ROM 0x0600B006 */
// @func 0x0600B006 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600afe0(u32, s16);

/* Resolves the index pair of a table entry: the byte at +4 selects a 16-bit
 * entry of the table whose base is the word at +52 (word index, so `shll`),
 * and the entry's sign is the first test. A negative entry stores -1 at +62
 * and returns early; otherwise, depending on the flag at +64, either the
 * pointed-to record supplies the new +56 word and the index from its +2 word,
 * or the previous +62 word is reused and +56 is cleared. The +48 base and the
 * chosen index are then folded together by FUN_0600afe0 and the result is
 * stored at +68; the index is latched at +62.
 *
 * The function starts by storing the argument at +52 and clearing +58, +60
 * and the byte at +65 (the `mov #0,r4` before them). */
void FUN_0600b006(u8 *p, u32 v)
{
    u32 tbl;
    u32 e;
    s16 idx;

    *(vu32 *)(p + 52) = v;
    *(vu16 *)(p + 58) = 0;
    *(vu16 *)(p + 60) = 0;
    *(vu8 *)(p + 65) = 0;

    tbl = *(vu32 *)(p + 52);
    idx = *(volatile s16 *)(tbl + 2 * (u32)*(volatile u8 *)(p + 4));

    if (idx < 0) {
        *(vu16 *)(p + 62) = 0xFFFF;
        return;
    }

    if (*(volatile u8 *)(p + 64) == 0) {
        e = *(vu32 *)(*(vu32 *)(p + 44) + ((u32)(s32)idx << 2));
        idx = *(volatile s16 *)(e + 2);
        *(vu16 *)(p + 56) = *(vu16 *)e;
    } else {
        idx = *(volatile s16 *)(p + 62);
        *(vu16 *)(p + 56) = 0;
    }

    *(vu32 *)(p + 68) = FUN_0600afe0(*(vu32 *)(p + 48), idx);
    *(vu16 *)(p + 62) = (u16)idx;
}
