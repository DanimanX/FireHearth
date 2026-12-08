/* ROM 0x0601B76C */
// @func 0x0601B76C DECOMPILED
#include "sh2.h"

/* Element store into an array of 36-byte records based at 0x0609AB2C:
 *   ((u32 *)0x0609AB2C)[index * 9] = value
 * The address is scaled with `exts.b`, i.e. the byte offset is truncated to a
 * signed char before it is added to the base, so the index is expected to be
 * one of a small set of non-negative values. */
#define G_0609AB2C 0x0609AB2Cu

void FUN_0601b76c(u32 value, u32 index)
{
    *(u32 *)(G_0609AB2C + (s32)(s8)(index * 36u)) = value;
}
