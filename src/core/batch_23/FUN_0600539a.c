/* ROM 0x0600539A */
// @func 0x0600539A DECOMPILED
#include "sh2.h"

/* Unlinks one node from a 20-byte-record table and reinitialises it.
 *
 *   idx  = *(s8 *)(obj + 15);            (`mov.b @(15,r13)`, sign-extended)
 *   FUN_060054a0(idx);                   (r4 = idx, result unused)
 *   p    = 0x060A1368 + (s8)(idx * 20);  (`shll2`/`add`/`shll2` then `exts.b`)
 *   if (*(s8 *)(p + 16) == 0)            (`mov.b`/`tst`/`bt`)
 *       return *(u32 *)(p + 4);          (record not in use: return current)
 *   node  = *(u32 *)(p + 8);             (r14)
 *   other = *(u32 *)(obj + 8);           (r11)
 *   *(u32 *)(p + 8) = *(u32 *)(node + 4);
 *   (*(s8 *)(p + 17))++;                 (byte counters, +17 then +16)
 *   (*(s8 *)(p + 16))--;
 *   FUN_06055fbc(node, 0, 20);           (memset of the record, r5 = 0, r6 = 20)
 *   node[0]  = free_arg;                 (tail, `mov.l @r15,r3`)
 *   node[1]  = obj;
 *   node[2]  = other;
 *   *(u8 *)(node + 15) = idx;
 *   *(u32 *)(obj + 8)  = node;
 *   *(u32 *)(other + 4) = node;          (store sits in the `bra` delay slot)
 *   return node;
 *
 * The field uses are inferred from the offsets only: +0/+4/+8 are words, the
 * byte at +15 is the index, +16 is a state/count byte and +17 a counter. */
extern void FUN_060054a0(s32 idx);
extern u8 *FUN_06055fbc(u8 *p, u8 c, u32 n);

u32 FUN_0600539a(u8 *obj, u32 free_arg)
{
    s8 idx = *(volatile s8 *)(obj + 15);
    u8 *p;
    u32 node;
    u32 other;

    FUN_060054a0(idx);

    p = (u8 *)(0x060A1368 + (s32)(s8)(idx * 20));
    if (*(volatile s8 *)(p + 16) == 0)
        return *(volatile u32 *)(p + 4);

    node = *(volatile u32 *)(p + 8);
    other = *(volatile u32 *)(obj + 8);

    *(volatile u32 *)(p + 8) = *(volatile u32 *)(node + 4);

    *(volatile u8 *)(p + 17) = (u8)(*(volatile s8 *)(p + 17) + 1);
    *(volatile u8 *)(p + 16) = (u8)(*(volatile s8 *)(p + 16) - 1);

    FUN_06055fbc((u8 *)node, 0, 20);

    *(volatile u32 *)(node + 8) = other;
    *(volatile u32 *)(node + 4) = (u32)obj;
    *(volatile u32 *)node = free_arg;
    *(volatile u8 *)(node + 15) = (u8)idx;
    *(volatile u32 *)(obj + 8) = node;
    *(volatile u32 *)(other + 4) = node;

    return node;
}
