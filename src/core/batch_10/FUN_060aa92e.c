/* ROM 0x060AA92E */
// @func 0x060AA92E DECOMPILED
#include "sh2.h"

#define G_060C0C9C (*(volatile u8  *)0x060C0C9C)   /* record index    */
#define G_060C0CA4 (*(volatile u32 *)0x060C0CA4)   /* record stride   */
#define G_060C0CB0 (*(volatile u32 *)0x060C0CB0)   /* table base      */

/* Stores the low byte of the argument into field +1 of record (index + 2):
 * base + (index + 2) * stride + 1. The multiply is a 32x32 `mul.l`, and macl
 * is saved/restored around it. */
void FUN_060aa92e(u8 v)
{
    u32 rec = ((u32)G_060C0C9C + 2) * G_060C0CA4 + G_060C0CB0;

    *(volatile u8 *)(rec + 1) = v;
}
