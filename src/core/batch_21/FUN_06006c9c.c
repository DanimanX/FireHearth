/* ROM 0x06006C9C */
// @func 0x06006C9C DECOMPILED
#include "sh2.h"

/* Dequeues one 12-byte event block (`add #-12,r15` / `mov r15,r4`; pool
 * 0x06006D98 = 0x060B52C0 fills it) and dispatches on the 32-bit code at +8
 * (`mov.l @(8,r0),r0`):
 *
 *   code == -25 (0xFFFFFFE7) or -1 (0xFFFFFFFF)
 *        -> `bsr 0x06006CF6`; if it returns 0, raise the callback, else drop
 *           the event (`tst r0,r0 / bf 0x06006CEE`).
 *   code == -23 (0xFFFFFFE9) or -2 (0xFFFFFFFE) -> raise the callback.
 *   any other non-zero code                   -> raise the callback.
 *   code == 0 -> nothing queued, return.
 *
 * The callback is the function pointer stored in high work RAM at 0x0600026C
 * (pool 0x06006D9C = 0x0600026C, `mov.l @r14,r3` / `jsr @r3`). Both tail
 * paths fall into the shared epilogue at 0x06006CEE, so the routine is
 * void. */
extern void FUN_060b52c0(u32 *block);
extern u32 FUN_06006cf6(void);

#define G_0600026C (*(u32 *)0x0600026C)

void FUN_06006c9c(void)
{
    u32 block[3];

    FUN_060b52c0(block);
    if (block[2] == 0)
        return;
    switch (block[2]) {
    case 0xFFFFFFE7u:           /* -25 */
    case 0xFFFFFFFFu:           /* -1 */
        if (FUN_06006cf6() != 0)
            break;
        ((void (*)(void))G_0600026C)();
        break;
    default:                    /* -23, -2 and every other code */
        ((void (*)(void))G_0600026C)();
        break;
    }
}
