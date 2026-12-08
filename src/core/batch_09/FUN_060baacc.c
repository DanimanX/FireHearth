/* ROM 0x060BAACC */
// @func 0x060BAACC DECOMPILED
#include "sh2.h"

/* Dispatch table in High Work RAM: 16-byte entries, second handler pointer at
 * +0x0C. */
#define TAB_060C5930 ((const u8 *)0x060C5930)

typedef void (*Handler_060baacc)(u8 *ctx);

/* Tail-dispatches through entry [ *(u32 *)(p+0x28) ] of the table at
 * 0x060C5930, calling its +0x0C field with (p+0x0C).  The context passed is
 * the sub-record starting at p+0x0C, whose own +0x1C is the index. */
void FUN_060baacc(u8 *p)
{
    u8 *ctx = p + 0x0C;
    u32 idx = *(u32 *)(ctx + 0x1C);
    Handler_060baacc fn;

    fn = (Handler_060baacc)(*(void *const *)(TAB_060C5930 + idx * 16 + 0x0C));
    fn(ctx);
}
