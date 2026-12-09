/* ROM 0x0603D874 */
// @func 0x0603D874 DECOMPILED
#include "sh2.h"

#define G_060A9476 (*(u16 *)0x060A9476)
#define G_060A4D0C (*(u8  *)0x060A4D0C)

extern void FUN_0603bdbc(s16 value, s16 *ptr);

void FUN_0603d874(s16 *dest, s16 stride)
{
    u16 local_buf[18];
    s16 *src_base;
    s16 *src_row;
    s16 *src_elem;
    s16 index;
    s16 count;
    s16 element;
    s16 i;

    src_base = &G_060A9476;
    for (i = 0; i < 18; i++) {
        local_buf[i] = src_base[i];
    }

    count = 5;
    index = 0;
    src_row = local_buf;
    src_elem = local_buf;

    do {
        element = (s16)G_060A4D0C;
        FUN_0603bdbc(element, src_row);
        index = index + 1;
        src_row = src_row + 16;
        src_elem = src_elem + 2;
    } while (index < count);
}
