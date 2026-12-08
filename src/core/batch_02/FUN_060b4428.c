/* ROM 0x060B4428 */
// @func 0x060B4428 DECOMPILED
#include "sh2.h"

extern void FUN_060b7ca4(u32 a, u32 b);

/* Wrapper around FUN_060b7ca4, which stores its two arguments into consecutive
 * High Work RAM cells; the registers are passed through untouched. */
void FUN_060b4428(u32 a, u32 b)
{
    FUN_060b7ca4(a, b);
}
