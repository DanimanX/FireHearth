/* ROM 0x060B553A */
// @func 0x060B553A DECOMPILED
#include "sh2.h"

/* Stores a value into a descriptor reached through the pointer cell at
 * 0x060C46C8 (High Work RAM) plus the literal byte offset 0x00B8
 * (`mov.w` pool entry 0x060B556C):
 *   d = (Blk *)(*(u32 *)0x060C46C8 + 0x00B8);
 *   d->value = arg;                                 (`mov.l r4,@(8,r14)`, in
 *                                                    the `bt/s` delay slot, so
 *                                                    it also runs when arg==0)
 *   if (arg != 0 && d->handler != 0)
 *       d->handler(d->context, arg);                 (jsr @r3, r5 = arg)
 *   return arg;
 * The descriptor layout (handler/+0, context/+4, value/+8) is inferred from
 * this one routine only; the meaning of the fields is not confirmed. */
typedef struct {
    void (*handler)(u32 context, u32 value); /* +0x00 */
    u32 context;                             /* +0x04 */
    u32 value;                               /* +0x08 */
} Blk_060C46C8;

#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

u32 FUN_060b553a(u32 value)
{
    Blk_060C46C8 *d = (Blk_060C46C8 *)(G_060C46C8 + 0x00b8);

    d->value = value;
    if (value != 0 && d->handler != 0)
        d->handler(d->context, value);
    return value;
}
