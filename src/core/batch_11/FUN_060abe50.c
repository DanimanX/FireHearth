/* ROM 0x060ABE50 */
// @func 0x060abe50 DECOMPILED
#include "sh2.h"

/* Destination table in work RAM; the eight halfwords land at +0x10. */
#define G_060C262C ((volatile u16 *)0x060C262C)

/* Copies eight halfwords from src to G_060C262C[8..15]. */
void FUN_060abe50(u16 *src)
{
    u16 i = 0;

    do {
        G_060C262C[8 + i] = src[i];
    } while (++i < 8);
}
