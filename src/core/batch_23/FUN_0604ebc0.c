/* ROM 0x0604EBC0 */
// @func 0x0604EBC0 DECOMPILED
#include "sh2.h"

/* Sets bit 15 of six words in two sub-records, then hands each one to the
 * table writer:
 *
 *   e = *(u32 *)(p + 0x00C0);              (`mov.w 0x0604EC92 -> 0x00C0` used
 *                                           as `mov.l @(r0,r4)`; pool literal
 *                                           0x0604ECA4 = 0x00008000 is the
 *                                           mask)
 *   s = *(u32 *)(e + 20);                  (`mov.l @(20,r13),r13`)
 *   for (i = 0; i < 6; i++)                (`mov #6,r4`, `add #-3` at the
 *       s->words[i] |= 0x8000;              loop head, `bf/s` back while
 *                                            the counter is non-zero, three
 *                                            `mov.w`/`or`/`mov.w` groups per
 *                                            pass)
 *   FUN_06007ac8(s->len * 8, s->idx, s->ptr);
 *                                          (r4 = `mov.w @r13` then `shll2`
 *                                           twice, r5 = `mov.w @(2,r13)`,
 *                                           r6 = `mov.l @(4,r13)`)
 *   s += 8;                                (`add #8,r13`)
 *   ... same six-word OR and the same call for the second sub-record, the
 *   last one as a `jmp` tail call.
 *
 * Where `s->words` is the word array pointed to by *(u32 *)(s + 4): the OR
 * loop walks that pointer with `add #2,r5`, six times in total. */
extern void FUN_06007ac8(u32 index, s32 count, const u16 *src);

void FUN_0604ebc0(u8 *p)
{
    u8 *e = (u8 *)*(volatile u32 *)(p + 0x00c0);
    u8 *s = (u8 *)*(volatile u32 *)(e + 20);
    s32 i;

    for (i = 0; i < 6; i++)
        ((volatile u16 *)*(volatile u32 *)(s + 4))[i] |= 0x8000;
    FUN_06007ac8((u32)*(volatile u16 *)s * 8,
                 (s32)*(volatile u16 *)(s + 2),
                 (const u16 *)*(volatile u32 *)(s + 4));

    s += 8;

    for (i = 0; i < 6; i++)
        ((volatile u16 *)*(volatile u32 *)(s + 4))[i] |= 0x8000;
    FUN_06007ac8((u32)*(volatile u16 *)s * 8,
                 (s32)*(volatile u16 *)(s + 2),
                 (const u16 *)*(volatile u32 *)(s + 4));
}
