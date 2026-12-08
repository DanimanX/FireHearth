/* ROM 0x0601D1C6 */
// @func 0x0601D1C6 DECOMPILED
#include "sh2.h"

/* Pointer table in High Work RAM; entry i is a byte pointer. */
#define TAB_060A4828 ((const u32 *)0x060A4828)
/* Byte table in High Work RAM, walked with a stride of 10. */
#define TAB_060BFC4C ((const u8 *)0x060BFC4C)

/* Takes object i from the table and copies the byte at
 * TAB_060BFC4C[(s8)(i * 10)] into its +0x89 field.  The index is a signed byte
 * (the original multiplies by 5, shifts left once and does `exts.b`), so it
 * wraps for i above 12. */
void FUN_0601d1c6(u32 i)
{
    u8 *p = (u8 *)TAB_060A4828[i];

    *(volatile u8 *)(p + 0x89) = TAB_060BFC4C[(s8)(i * 10)];
}
