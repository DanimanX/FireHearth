/* ROM 0x0603BF28 */
// @func 0x0603BF28 DECOMPILED
#include "sh2.h"

extern void FUN_0603b098(void);

/* Playfield coordinates and the frame counter driven here, all in High Work
 * RAM.  The mov.w pool words are 0x0170 at 0x0603C040 (limit) and 0x02A0 at
 * 0x0603C042 (large step). */
#define W_060A4D2C (*(u16 *)0x060A4D2C)
#define W_060A4D30 (*(u16 *)0x060A4D30)
#define W_060A4D32 (*(u16 *)0x060A4D32)
#define W_060A4D36 (*(u16 *)0x060A4D36)
#define W_060A4D3A (*(u16 *)0x060A4D3A)
#define W_060A4D3E (*(u16 *)0x060A4D3E)
#define W_060A4CF4 (*(u16 *)0x060A4CF4)

/* Scroll step selector.  When the 0x060A4D36 coordinate has reached 0x0170
 * the helper runs, the three coordinates recede by 0x02A0 and the counter
 * 0x060A4CF4 is set to 10 in the `bra` delay slot.  Otherwise the first two
 * coordinates and 0x060A4D3E move back by 16 while the other three advance
 * by 16.  All updates are 16-bit read-modify-write pairs (`mov.w` load then
 * `mov.w` store). */
void FUN_0603bf28(void)
{
    if ((s16)W_060A4D36 >= 0x0170) {
        FUN_0603b098();
        W_060A4D32 = (u16)((s16)W_060A4D32 - 0x02A0);
        W_060A4D36 = (u16)((s16)W_060A4D36 - 0x02A0);
        W_060A4D3A = (u16)((s16)W_060A4D3A - 0x02A0);
        W_060A4CF4 = 10;
        return;
    }
    W_060A4D2C = (u16)((s16)W_060A4D2C - 16);
    W_060A4D30 = (u16)((s16)W_060A4D30 - 16);
    W_060A4D32 = (u16)((s16)W_060A4D32 + 16);
    W_060A4D36 = (u16)((s16)W_060A4D36 + 16);
    W_060A4D3A = (u16)((s16)W_060A4D3A + 16);
    W_060A4D3E = (u16)((s16)W_060A4D3E - 16);
}
