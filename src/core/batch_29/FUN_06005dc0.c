/* ROM 0x06005DC0 */
// @func 0x06005DC0 DECOMPILED
#include "sh2.h"

/* Initialises the tile/sprite layer list and then flushes it.
 *
 * Evidence:
 *   `sp` is lowered by 8 (`add #-8,r15`) and the only buffer touched is that
 *   8-byte scratch area (`r14 = r13 = sp`), used as two halfword pairs.
 *   pool 0x06005ED8 = 0x060AFB14 -> FUN_060afb14, called with r4 = 1
 *   (delay slot `mov #1,r4`).
 *   The pair written before the first bank call comes from the inline pool
 *   words 0x06005EC8 = 0x013F (319) and 0x06005ECA = 0x00DF (223) - the
 *   screen size of a 320x224 mode.
 *   pool 0x06005EDC = 0x060AFED8 -> FUN_060afed8(0, rect) (r4 = 0 in the
 *   delay slot, r5 = rect).
 *   The second rectangle is written at rect+4 (`add #4,r4`) while rect[0..1]
 *   are cleared, then pool 0x06005EE0 = 0x060AFFC4 -> FUN_060affc4(0, rect).
 *   rect[0..1] are cleared again and pool 0x06005EE4 = 0x060AFDCE ->
 *   FUN_060afdce(0, rect) is called with r4 = r0 (still zero).
 *   pool 0x06005EE8 = 0x060AFBD8 -> FUN_060afbd8 takes no register input
 *   (it overwrites r4-r6 before use), so it is called with no arguments.
 *   The four callee-saved registers and pr are restored before `rts`. */
extern void FUN_060afb14(u32 mode);
extern void FUN_060afed8(u32 bank, u16 *rect);
extern void FUN_060affc4(u32 bank, u16 *rect);
extern void FUN_060afdce(u32 bank, u16 *rect);
extern void FUN_060afbd8(void);

void FUN_06005dc0(void)
{
    u16 rect[4];   /* the 8-byte frame at sp */

    FUN_060afb14(1);

    rect[0] = 0x013F;   /* inline pool word 0x06005EC8 */
    rect[1] = 0x00DF;   /* inline pool word 0x06005ECA */
    FUN_060afed8(0, rect);

    rect[0] = 0;
    rect[1] = 0;
    rect[2] = 0x013F;
    rect[3] = 0x00DF;
    FUN_060affc4(0, rect);

    rect[0] = 0;
    rect[1] = 0;
    FUN_060afdce(0, rect);

    FUN_060afbd8();
}
