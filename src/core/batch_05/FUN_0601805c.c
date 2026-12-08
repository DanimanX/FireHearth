/* ROM 0x0601805C */
// @func 0x0601805C DECOMPILED
#include "sh2.h"

/* Two adjacent bytes in High Work RAM.  The byte itself is stored
 * unconditionally (the store is in the `bt` delay slot), and only when the
 * value is zero is the following byte cleared as well.  The meaning of the
 * pair is not known, so the addresses stay unnamed. */
#define G_0609AB09 (*(volatile u8 *)0x0609AB09)
#define G_0609AB0A (*(volatile u8 *)0x0609AB0A)

void FUN_0601805c(u32 value)
{
    G_0609AB09 = (u8)value;
    if (value == 0)
        G_0609AB0A = 0;
}
