/* ROM 0x06030A0C */
// @func 0x06030A0C DECOMPILED
#include "sh2.h"

/* FUN_06007AC8(start, count, src) uploads `count` halfwords from `src` to
 * the VRAM word address `start` -- same shape as the call sites recorded in
 * src/core/batch_07/FUN_0603a54c.c and src/core/batch_12/FUN_06009dd8.c. */
extern void FUN_06007ac8(u32 start, u32 count, const void *src);

/* Uploads one 32-byte character from the table at 0x060A493C plus the two
 * fixed control blocks, after re-pointing one link of the second table.
 *
 *   off = ((index << 2) << 2) << 1;                  (index * 32)
 *   FUN_06007ac8(0x03E0, 16, 0x060A493C + off);      (pool 0x06030A9A)
 *   FUN_06007ac8(0x03D0,  8, 0x0606C906);            (pool 0x06030A9C)
 *   off = ((index + 1) << 2) << 2 << 1;              ((index + 1) * 32)
 *   FUN_06007ac8(0x03D8,  8, 0x0606C906 + off);      (pool 0x06030A9E)
 *
 * The index is spilled to the stack at entry (`mov.l r4,@r15`) because the
 * register is reused as the third argument; the pool words at 0x06030A9A,
 * 0x06030A9C and 0x06030A9E hold 0x03E0, 0x03D0 and 0x03D8 (they are read
 * with `mov.w`, whose PC-relative base is not 4-byte aligned). */
void FUN_06030a0c(u32 index)
{
    u32 off;

    off = ((index << 2) << 2) << 1;
    FUN_06007ac8(0x03E0, 16, (const void *)(0x060A493C + off));

    FUN_06007ac8(0x03D0, 8, (const void *)0x0606C906);

    off = ((index + 1) << 2) << 2;
    off = off << 1;
    FUN_06007ac8(0x03D8, 8, (const void *)(0x0606C906 + off));
}
