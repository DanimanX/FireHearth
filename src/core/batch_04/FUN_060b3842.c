/* ROM 0x060B3842 */
// @func 0x060B3842 DECOMPILED
#include "sh2.h"

extern void FUN_06055fbc(void);

/* Byte fill with a fixed value: r4 stays the caller's first argument, r5 is
 * overwritten with 0 (`mov #0,r5`) and the caller's second argument is moved
 * into r6 -- FUN_06055fbc(dst, byte, count) stores r5 as a byte `count` times.
 * The `jmp @r3` is the return path; the `add #4,r15` delay slot only drops the
 * spill slot. */
void *FUN_060b3842(u32 dst, u32 count)
{
    return ((void *(*)(u32, u32, u32))(void *)FUN_06055fbc)(dst, 0, count);
}
