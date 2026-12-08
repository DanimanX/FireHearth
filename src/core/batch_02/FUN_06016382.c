/* ROM 0x06016382 */
// @func 0x06016382 DECOMPILED
#include "sh2.h"

/* Clears the byte between the two cells above. The 1995 compiler materialises
 * the zero in r2 before setting up the pointer; the store is in the delay slot. */
#define G_0609AB01 (*(u8 *)0x0609AB01)

void FUN_06016382(void)
{
    G_0609AB01 = 0;
}
