/* ROM 0x06009372 */
// @func 0x06009372 DECOMPILED
#include "sh2.h"

/* Starts a stream transfer on an existing handle:
 *   *(u16 *)obj       = a;                 (`mov.w r5,@r14`)
 *   *(u16 *)(obj + 2) = b;                 (`mov.w r6,@r15` then reload)
 *   n = b * 2;                             (`shll r4`)
 *   h = FUN_06006664(n, 2);                (r5 = 2; allocator, pool literal
 *                                           0x06006664)
 *   *(u32 *)(obj + 4) = h;                 (store runs in the `bf/s` delay
 *                                           slot, i.e. unconditionally)
 *   if (h == 0) {                          (allocation failure)
 *       FUN_06042e00();                    (pushes the constant 0x060A766C
 *       FUN_06042e04();                     as a stack argument; both are
 *                                           `bra <self>` spin traps - see
 *                                           batch_00 - so they never return)
 *   }
 *   return FUN_06055f78(h, src, n);        (`jmp` tail call: r4 = obj[1],
 *                                           r5 = the fourth argument,
 *                                           r6 = n; FUN_06055f78 is the
 *                                           memmove-shaped byte copier)
 * a/b are the word arguments in r5/r6, src the pointer in r7. */
extern u32 FUN_06006664(u32 size, u16 bucket);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern u32 FUN_06055f78(u32 dst, u32 src, u32 n);

u32 FUN_06009372(u8 *obj, u16 a, u16 b, u32 src)
{
    u32 n;
    u32 h;

    *(volatile u16 *)obj = a;
    *(volatile u16 *)(obj + 2) = b;

    n = (u32)b * 2;
    h = FUN_06006664(n, 2);
    *(volatile u32 *)(obj + 4) = h;

    if (h == 0) {
        FUN_06042e00();
        FUN_06042e04();
    }

    return FUN_06055f78(h, src, n);
}
