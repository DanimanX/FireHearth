/* ROM 0x0601D0B8 */
// @func 0x0601D0B8 DECOMPILED
#include "sh2.h"

extern void FUN_0601d1c6(s32 index);

#define G_060A48CA (*(volatile u16 *)0x060A48CA)

/* Nudges one byte field of the 10-byte record table at 0x060BFC4A.
 *
 *   base = 0x060BFC4A + (s8)(index * 10)     (((index<<2)+index)<<1, exts.b)
 *   v    = (s8)(u8)(base[2] + delta)         (`mov.b @(2,r..)`, add, exts.b)
 *   if (v > 0)                               (cmp/pl)
 *       clamp = (s8)base[1];                 (`mov.b @(1,..)` in the bt/s
 *                                             delay slot, so it is loaded on
 *                                             both paths)
 *       out = (v >= clamp) ? base[1] : (u8)v;
 *   else
 *       out = 0;
 *   base[2] = out;
 *   if (*(u32 *)(0x060A4828 + index*4) != 0) {
 *       FUN_0601d1c6(index);
 *       (*(u8 **)(0x060A4828 + index*4))[0x89] = out;   (pointer re-read
 *                                                        after the call)
 *   }
 *   *(u16 *)0x060A48CA = (u16)(s8)out;
 *   return (s8)out;
 *
 * The return value is the `exts.b` of the stored byte, which the listing
 * computes twice: once for the halfword store at 0x060A48CA and once for r0. */
s32 FUN_0601d0b8(s32 delta, s32 index)
{
    u8 *base;
    u8 *entry;
    s32 v;
    u8 out;

    base = (u8 *)(0x060BFC4Au + (u32)(s32)(s8)(index * 10));
    v = (s32)(s8)(u8)(*(volatile u8 *)(base + 2) + delta);

    if (v > 0) {
        if (v >= (s32)(s8)*(volatile u8 *)(base + 1))
            out = *(volatile u8 *)(base + 1);
        else
            out = (u8)v;
    } else {
        out = 0;
    }
    *(volatile u8 *)(base + 2) = out;

    entry = (u8 *)*(volatile u32 *)(0x060A4828u + (u32)index * 4);
    if (entry != 0) {
        FUN_0601d1c6(index);
        entry = (u8 *)*(volatile u32 *)(0x060A4828u + (u32)index * 4);
        *(volatile u8 *)(entry + 0x89) = out;
    }

    G_060A48CA = (u16)(s32)(s8)out;
    return (s32)(s8)out;
}
