/* ROM 0x0600951A */
// @func 0x0600951a DECOMPILED
#include "sh2.h"

/* 0x0600951A is a tail-branch entry: `bra 0x06009522` with `mov #1,r4` in the
 * delay slot.  The body it enters is shared with a second entry at 0x0600951E
 * (`bra 0x06009522` / `mov #0,r4`), which has no symbol; both preset the
 * argument register and fall into the common body, which is what is written
 * here with arg == 1.
 *
 * Body: keep a handle from FUN_06006830(0x060A76BC), ask FUN_060094d8 for a
 * count (its argument is the halfword at 0x060BFBCC, loaded in the `bsr`
 * delay slot), and for each positive count store FUN_0600956c(handle, arg)
 * into the array at 0x060908D0 (r14 walks it with `add #4,r14`).  The loop is
 * a do/while drawn as `bf/s` back to the call, `cmp/ge r12,r13` testing
 * i >= count.  The epilogue is a `jmp @r3` to FUN_06006938(handle) with the
 * final `mov.l @r15+,r14` in its delay slot; the symbol's declared size
 * (0x4E) stops four bytes short of that jump. */
extern u32 FUN_06006830(u32 p);
extern s32 FUN_060094d8(u32 code);
extern u32 FUN_0600956c(u32 handle, u32 arg);
extern void FUN_06006938(u32 handle);

#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)

void FUN_0600951a(void)
{
    u32 handle;
    s32 count;
    u32 *dst;
    s32 i;

    handle = FUN_06006830(0x060A76BC);
    count = FUN_060094d8(G_060BFBCC);
    if (count > 0) {
        dst = (u32 *)0x060908D0;
        for (i = 0; i < count; i++)
            *dst++ = FUN_0600956c(handle, 1);
    }
    FUN_06006938(handle);
}
