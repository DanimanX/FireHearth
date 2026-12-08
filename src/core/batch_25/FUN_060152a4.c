/* ROM 0x060152A4 */
// @func 0x060152A4 DECOMPILED
#include "sh2.h"

/* FUN_06007fa2(size, flags) allocates; the third argument travels on the
 * stack (`mov.l r5,@r15` before the jsr and `mov.w @(2,r15)` afterwards read
 * the high half of that word back). */
extern u32 FUN_06007fa2(u32 a, u32 b, u32 c);
extern u32 FUN_060091a2(u32 a);

/* Object id looked up by FUN_060091a2() (mov.w pool word 0x00F1 at
 * 0x06015364) and the displacement 0x0084 of the word copied from the record
 * (mov.w pool word at 0x06015366). */
#define G_06015364 (*(u16 *)0x06015364)
#define G_06015366 (*(u16 *)0x06015366)

/* Builds an effect object from a 0xF1 descriptor.  The allocation is
 * FUN_06007fa2(a, 4, b) with 4 in the jsr delay slot; the record pointer from
 * FUN_060091a2(0xF1) lands at +192 last.  Fields: +0 = 0x060152FA (the pool
 * literal at 0x06015370), +20/+22 = the record word and the high half of b,
 * +64/+68 = the record dwords at +4/+8, +82 = -3, +0x84 = the record word at
 * +12, +0x86/+0x87 = the record byte at +16. */
void FUN_060152a4(u32 a, u32 b)
{
    u8 *p;
    u8 *q;
    u16 off = G_06015366;

    p = (u8 *)FUN_06007fa2(a, 4, b);
    *(u32 *)p = 0x060152FA;
    q = (u8 *)FUN_060091a2(G_06015364);
    *(u16 *)(p + 20) = *(u16 *)q;
    *(u16 *)(p + 22) = (u16)(b >> 16);
    *(u32 *)(p + 68) = *(u32 *)(q + 8);
    *(u32 *)(p + 64) = *(u32 *)(q + 4);
    *(u16 *)(p + 82) = 0xFFFD;              /* mov #-3 */
    *(u16 *)(p + off) = *(u16 *)(q + 12);   /* +0x84 */
    *(u8 *)(p + off + 3) = *(u8 *)(q + 16); /* +0x87 */
    *(u8 *)(p + off + 2) = *(u8 *)(q + 16); /* +0x86 */
    *(u32 *)(p + 192) = (u32)q;
}
