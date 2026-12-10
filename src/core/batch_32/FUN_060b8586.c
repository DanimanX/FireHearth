/* ROM 0x060B8586 */
// @func 0x060B8586 DECOMPILED
#include "sh2.h"

extern void FUN_06055db0(u32 *dest, u32 count, u32 value);

#define G_060B8648 (*(u16 *)0x060B8648)
#define G_060B864A (*(u16 *)0x060B864A)
#define G_060B864C (*(u16 *)0x060B864C)
#define G_060B864E (*(u16 *)0x060B864E)
#define G_060B8650 (*(u16 *)0x060B8650)
#define G_060B8652 (*(u16 *)0x060B8652)
#define G_060B8654 (*(u16 *)0x060B8654)
#define G_060B8656 (*(u16 *)0x060B8656)
#define G_060B8658 (*(u16 *)0x060B8658)
#define G_060B865A (*(u16 *)0x060B865A)
#define G_060B865C (*(u16 *)0x060B865C)
#define G_060B865E (*(u16 *)0x060B865E)

void FUN_060b8586(u32 *base)
{
    u32 *ptr0;
    u32 *ptr1;
    u32 *ptr2;
    u32 *ptr3;
    u32 loop_count;
    u32 loop_index;
    u32 fill_value;
    u32 *dest;
    u32 temp;
    u32 offset;

    ptr0 = base + G_060B8650;
    ptr1 = base + G_060B8654;
    ptr2 = base + G_060B8658;
    ptr3 = base + G_060B865C;

    temp = (u32)(G_060B864E + base + G_060B864C);
    *ptr0 = temp;

    temp = (u32)(G_060B8652 + base + G_060B864C);
    *ptr1 = temp;

    temp = (u32)(G_060B8656 + base + G_060B864C);
    *ptr2 = temp;

    temp = (u32)(G_060B865A + base + G_060B864C);
    *ptr3 = temp;

    loop_count = 0;
    loop_index = 0;

    do {
        fill_value = (loop_count == 24) ? 2 : 1;

        offset = loop_index * 4;

        dest = ptr0 + offset;
        FUN_06055db0(dest, fill_value, (u32)(G_060B8650 + base + offset));

        dest = ptr1 + offset;
        FUN_06055db0(dest, fill_value, (u32)(G_060B8654 + base + offset));

        dest = ptr2 + offset;
        FUN_06055db0(dest, fill_value, (u32)(G_060B8658 + base + offset));

        dest = ptr3 + offset;
        FUN_06055db0(dest, fill_value, (u32)(G_060B865C + base + offset));

        loop_index++;
    } while (loop_index < G_060B864A);
}
