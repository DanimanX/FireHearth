/* ROM 0x06030744 */
// @func 0x06030744 DECOMPILED
#include "sh2.h"

extern void FUN_060afdce(u32, void *);
extern void FUN_06030912(void);
extern void FUN_06030a72(void);
extern void FUN_06030946(void);
extern void FUN_06030a7a(u32, u32, u32, u32);

/* Wraps a two-word parameter block: the word args are packed into a 4-byte
 * stack record, selected with the constant 0x03BF (`mov.w 0x6030860`),
 * three timers are ticked, and if the current player record (index byte at
 * 0x060BFC30, stride 10 from 0x060BFC4A) has a positive byte at +6 the pair
 * of bytes at +6/+7 is handed to FUN_06030a7a slot (27, 26). The block is
 * then cleared and sent again. Index truncation follows the listing's
 * `exts.b`: (s8)(10 * (s8)byte) and (s8)index. */
void FUN_06030744(u16 a, u16 b)
{
    u16 pair[2];
    s32 idx;
    s32 off;

    pair[0] = a;
    pair[1] = b;
    FUN_060afdce(0x03BF, pair);

    FUN_06030912();
    FUN_06030a72();
    FUN_06030946();

    idx = *(volatile s8 *)0x060BFC30;
    off = (s8)(10 * idx);
    if (*(volatile s8 *)(0x060BFC4A + off + 6) > 0) {
        FUN_06030a7a(27, 26, (u32)(s8)idx,
                     (u32)*(volatile s8 *)(0x060BFC4A + off + 7));
    }

    pair[0] = 0;
    pair[1] = 0;
    FUN_060afdce(0x03BF, pair);
}
