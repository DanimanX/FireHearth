/* ROM 0x06040CCA */
// @func 0x06040cca DECOMPILED
#include "sh2.h"

/* Byte table entry in work RAM; meaning unknown. */
#define G_060BFC49 (*(volatile s8 *)0x060BFC49)

/* Writes a byte to p[1] and returns the value written (as a signed byte
 * widened to 32 bits). 0x7F is a sentinel: the table byte is stored and
 * returned. Values above -127 store the value itself, the rest store the
 * negated table byte. r4 is only read (the store goes through it), so it is
 * the pointer argument. */
s32 FUN_06040cca(u8 *p, u32 a1)
{
    s32 g = G_060BFC49;
    s32 v = (s8)a1;

    if (v == 0x7F) {
        p[1] = (u8)g;
        return g;
    }
    if (v > -127) {
        p[1] = (u8)v;
        return v;
    }
    p[1] = (u8)(-g);
    return -g;
}
