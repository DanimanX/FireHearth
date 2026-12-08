/* ROM 0x0603B918 */
// @func 0x0603B918 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u32, u32, u32);

/* Issues the three draw calls of a screen slot: the slot index (word
 * argument) is scaled by 16 and combined with the signed words at 0x060A4D4E
 * (x) and 0x060A4D50 (y) to place the first call at (x+16, y+16*i+20) with
 * shape 26. FUN_0603bdbc(x, y, shape) repacks its arguments onto the stack
 * for FUN_060b0514.
 *
 * The second call is placed at x+0x110 while the counter word at 0x0607442E
 * is below 93 and its byte in the map at 0x060A4A02 is not 0xFF (shape 75,
 * y+112). The third is unconditional for a non-zero counter: (x+0x110, y)
 * with shape 76, delivered by the `bra` tail (`mov.l @r15+,r14` is its delay
 * slot; 0x0110 is the `mov.w` pool word at 0x0603BA24). */
void FUN_0603b918(u32 slot)
{
    s32 x = (s16)*(volatile u16 *)0x060A4D4E;
    s32 y = (s16)*(volatile u16 *)0x060A4D50;
    s32 i = (s16)(u16)slot;
    u32 n;

    FUN_0603bdbc((u32)(x + 16), (u32)(i * 16 + y + 20), 26);

    n = (u16)*(volatile u16 *)0x0607442E;
    if (n < 93) {
        if (*(volatile u8 *)(0x060A4A02 + n) != 0xFF)
            FUN_0603bdbc((u32)(x + 0x110), (u32)(y + 112), 75);
    }

    if ((s32)(u16)*(volatile u16 *)0x0607442E > 0)
        FUN_0603bdbc((u32)(x + 0x110), (u32)y, 76);
}
