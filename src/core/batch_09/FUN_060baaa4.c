/* ROM 0x060BAAA4 */
// @func 0x060BAAA4 DECOMPILED
#include "sh2.h"

/* Dispatch table in High Work RAM: 16-byte entries, handler pointer at +8. */
#define TAB_060C5930 ((void *const *)0x060C5930)

typedef void (*Handler_060baaa4)(u32 a0, u32 *ctx);

/* Tail-dispatches through entry [ *(u32 *)(a1+0x1C) ] of the table at
 * 0x060C5930, calling its +8 field with (a0, a1+0x1C).  The index is not
 * bounds-checked. */
void FUN_060baaa4(u32 a0, u8 *a1)
{
    u32 idx = *(u32 *)(a1 + 0x1C);
    Handler_060baaa4 fn;

    fn = (Handler_060baaa4)(*(void *const *)((const u8 *)TAB_060C5930 + idx * 16 + 8));
    fn(a0, (u32 *)(a1 + 0x1C));
}
