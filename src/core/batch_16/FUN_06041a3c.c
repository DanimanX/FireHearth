/* ROM 0x06041A3C */
// @func 0x06041A3C DECOMPILED
#include "sh2.h"

extern void FUN_06040044(u32);
extern void FUN_06041572(u32);

/* Releases the record of object index r4.
 *   pool[0x06041A70] = 0x060A6C10  record table base
 *   r14 = r4 * 3 (`shll`, `add r3`), then `shll2` (x4) and `shll` (x2) give
 *   24 bytes per record; `extu.b r14,r14` truncates the byte offset to 8 bits
 *   before the base is added.
 *   r4 = *(u32 *)(record + 20); a null pointer returns immediately (the `bt`
 *   lands on the epilogue at 0x06041A6A, which never sets r0).
 *   pool[0x06041A74] = 0x06040044  called with the same pointer after
 *                                  `mov.b` stores 2 at its first byte; the
 *                                  `jsr` delay slot reloads the pointer from
 *                                  the record.
 *   `bra 0x06041572` with `mov.l @r15+,r14` in the delay slot tail-calls
 *   FUN_06041572(record). */
void FUN_06041a3c(u32 index)
{
    u8 *record;
    u32 handle;

    record = (u8 *)(0x060A6C10 + (u8)(index * 24));
    handle = *(u32 *)(record + 20);
    if (handle == 0)
        return;

    *(u8 *)handle = 2;
    FUN_06040044(*(u32 *)(record + 20));
    FUN_06041572((u32)record);
}
