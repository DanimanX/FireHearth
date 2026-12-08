/* ROM 0x060B4FFE */
// @func 0x060B4FFE DECOMPILED
#include "sh2.h"

/* Tears down / closes a descriptor, with several early returns.
 *   if (arg == 0) return FUN_060B553A(-11);     (`mov #-11,r4`, `bra`
 *                                               tail call, pool 0x060B5038
 *                                               region: 0x060B553A)
 *   if (*(u32 *)(arg+8) == 0) goto done;
 *   if (*(u32 *)(arg+8) == 0xFFFFFFFF) return FUN_060B4FD4(arg);
 *   v = FUN_060B5872(arg);  if ((s32)v < 0) return v;
 *   if (FUN_060B5918(arg) == 6) {          (`cmp/eq #6` + `bf/s`, whose delay
 *                                            slot is `mov r0,r4`)
 *       v = FUN_060B5872(arg);  if ((s32)v < 0) return v;
 *       if (FUN_060B5AEA(arg) != 0) {
 *           *(u32 *)(arg+4) = 0;  *(u32 *)(arg+8) = 0;
 *           FUN_060B55E4(arg);
 *       }
 *   }
 * done:
 *   FUN_060B553A(0);                        (`mov #0,r4` in the delay slot)
 *   return *(u32 *)(arg+8);
 * config/symbols.txt records 116 bytes, which stops in the middle of the
 * `lds.l @r15+,pr` at 0x060B5070; the `rts` is at 0x060B5072. */
extern u32 FUN_060b553a(u32 value);
extern u32 FUN_060b4fd4(u32 p);
extern u32 FUN_060b5872(u32 p);
extern u32 FUN_060b5918(u32 p);
extern u32 FUN_060b5aea(u32 p);
extern void FUN_060b55e4(u32 p);

u32 FUN_060b4ffe(u32 p)
{
    u32 v;

    if (p == 0)
        return FUN_060b553a(0xFFFFFFF5u);   /* -11 */

    if (*(u32 *)(p + 8) == 0)
        goto done;
    if (*(u32 *)(p + 8) == 0xFFFFFFFFu)
        return FUN_060b4fd4(p);

    v = FUN_060b5872(p);
    if ((s32)v < 0)
        return v;

    if (FUN_060b5918(p) == 6) {
        v = FUN_060b5872(p);
        if ((s32)v < 0)
            return v;
        if (FUN_060b5aea(p) != 0) {
            *(u32 *)(p + 4) = 0;
            *(u32 *)(p + 8) = 0;
            FUN_060b55e4(p);
        }
    }

done:
    FUN_060b553a(0);
    return *(u32 *)(p + 8);
}
