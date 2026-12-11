/* ROM 0x060AA8B4 */
// @func 0x060AA8B4 DECOMPILED
#include "sh2.h"

extern void FUN_060aa910(void);
extern void FUN_060aa92e(void);

/* Drains a work counter: while the count at 0x060C0D04 is positive and the
 * position at 0x060C0CA4 is below the limit word at 0x060C0C9A, it calls
 * FUN_060aa910(240) and FUN_060aa92e(15), decrements the counter and advances
 * the position.
 *
 * Evidence:
 *   `mov.w 0x60aa8f8,r12` = 0x00F0, handed over as `extu.b r12,r4` in the
 *   `bsr 0x60AA910` delay slot.
 *   `bsr 0x60AA92E` with `mov #15,r4` in the delay slot.
 *   pool 0x060AA908 = 0x060C0D04 is read/written with `mov.l @r14` / `add
 *   #-1,r2` / `mov.l r2,@r14`, and pool 0x060AA904 = 0x060C0CA4 with `mov.l
 *   @r13` / `add #1,r3` / `mov.l r3,@r13`.
 *   The loop head at 0x60AA8DA is `mov.l @r14,r2` / `cmp/pl r2` / `bf` to the
 *   epilogue; pool 0x060AA90C = 0x060C0C9A is read with `mov.w @r2,r2` +
 *   `extu.w`, compared against 0x060C0CA4 with `cmp/ge` and `bf 0x60AA8C6`
 *   jumps back to the body. */
#define FN_060AA910 ((void (*)(u8))(void *)FUN_060aa910)
#define FN_060AA92E ((void (*)(u32))(void *)FUN_060aa92e)

#define G_060C0C9A (*(volatile u16 *)0x060C0C9A)
#define G_060C0CA4 (*(volatile u32 *)0x060C0CA4)
#define G_060C0D04 (*(volatile u32 *)0x060C0D04)

void FUN_060aa8b4(void)
{
    goto check;
    do {
        FN_060AA910(0xF0);
        FN_060AA92E(15);
        G_060C0D04 = G_060C0D04 - 1;
        G_060C0CA4 = G_060C0CA4 + 1;
check:
        ;
    } while ((s32)G_060C0D04 > 0 && (s32)G_060C0CA4 < (s32)G_060C0C9A);
}
