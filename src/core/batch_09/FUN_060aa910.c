/* ROM 0x060AA910 */
// @func 0x060AA910 DECOMPILED
#include "sh2.h"

/* Slot count (byte), row stride (word) and base address of a table, all kept
 * in High Work RAM.  Their real meaning is unknown; only the arithmetic is
 * established by the disassembly. */
#define G_060C0C9C (*(volatile u8 *)0x060C0C9C)
#define G_060C0CA4 (*(volatile u32 *)0x060C0CA4)
#define G_060C0CB0 (*(volatile u32 *)0x060C0CB0)

/* base + (count + 2) * stride, then one byte stored there.  The count is
 * zero-extended from a byte before the +2, exactly as `extu.b`/`add #2` do. */
void FUN_060aa910(u8 v)
{
    u32 off = (u32)(G_060C0C9C + 2) * G_060C0CA4;

    *(volatile u8 *)(off + G_060C0CB0) = v;
}
