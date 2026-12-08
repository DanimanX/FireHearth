/* ROM 0x060B54BE */
// @func 0x060B54BE DECOMPILED
#include "sh2.h"

extern void FUN_060bab66(u32 a, u32 b);

/* Handler invoked through the dispatching table (call site only): the second
 * word of the 16-byte record at r3+4+index*16, called as (p + 12, 1). */
typedef void (*FUN_060b54be_fn)(u8 *p, u32 flag);

/* Unlinks the object p from the global context when it is the registered
 * one.
 *
 *   obj = *(u32 *)0x060C46C8;                 (`mov.l @r13,r4`, r13 holds
 *                                              the literal 0x060C46C8)
 *   if (obj[0xA8/4] == p || obj[0xA8/4] == 0)  (bt/s on the equality, then
 *                                              `tst r4,r4; bf` skips the
 *                                              block only for a *foreign*
 *                                              non-null pointer)
 *   {
 *       obj[0xA8/4] = 0;
 *       obj = *(u32 *)0x060C46C8;              (re-read after the store)
 *       ((fn)(*(u32 *)(obj + 4 + p[10] * 16 + 4)))(p + 12, 1);
 *           -- `mov.l @(28,r14),r2` with r14 = p + 12 is p[10] (offset 40),
 *              then `shll2/shll2` = *16 and `add r3,r2` with r3 = obj + 4;
 *              the called address is the record's word at +4.
 *       *(u32 *)(p + 92) = 0;                  (`mov #80,r0` on r14 = p+12)
 *       *(u32 *)(p + 100) = 0;                 (`mov #88,r0`)
 *   }
 *   obj = *(u32 *)0x060C46C8;
 *   if (*(u32 *)(obj + 0xB4) == p) {
 *       *(u32 *)(obj + 0xB4) = 0;
 *       FUN_060bab66(p, -1);                   (tail call: `jmp @r3`, r4 = p,
 *                                               r5 = `mov #-1,r5`)
 *   }
 *
 * r11 (zero) is loaded once and used for every cleared word. */
void FUN_060b54be(u32 *p)
{
    u32 *obj;
    u32 field;
    u32 *entry;
    FUN_060b54be_fn fn;

    obj = (u32 *)*(volatile u32 *)0x060C46C8;
    field = *(volatile u32 *)((u8 *)obj + 0xA8);

    if (field == (u32)p || field == 0) {
        *(volatile u32 *)((u8 *)obj + 0xA8) = 0;

        obj = (u32 *)*(volatile u32 *)0x060C46C8;
        entry = (u32 *)((u8 *)obj + 4 +
                        *(volatile u32 *)((u8 *)p + 40) * 16);
        fn = (FUN_060b54be_fn)*(volatile u32 *)((u8 *)entry + 4);
        fn((u8 *)p + 12, 1);

        *(volatile u32 *)((u8 *)p + 92) = 0;
        *(volatile u32 *)((u8 *)p + 100) = 0;
    }

    obj = (u32 *)*(volatile u32 *)0x060C46C8;
    if (*(volatile u32 *)((u8 *)obj + 0xB4) == (u32)p) {
        *(volatile u32 *)((u8 *)obj + 0xB4) = 0;
        FUN_060bab66((u32)p, 0xFFFFFFFFu);
    }
}
