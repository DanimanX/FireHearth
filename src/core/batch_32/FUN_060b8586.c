/* ROM 0x060B8586 */
// @func 0x060B8586 DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad_000[0x180];
    u32 *ptr0;
    u32 *ptr1;
    u32 *ptr2;
    u32 *ptr3;
    u32 table0[256];
    u32 table1[256];
    u32 table2[256];
    u32 table3[256];
    u32 data[1];
} Struct060B8586;

void FUN_060b8586(Struct060B8586 **arg0, s32 arg1)
{
    Struct060B8586 *base;
    u32 i;
    s32 shift;

    base = *arg0;
    base->ptr0 = base->table0 + 128;
    base->ptr1 = base->table1 + 128;
    base->ptr2 = base->table2 + 128;
    base->ptr3 = base->table3 + 128;

    if (arg1 == 24) {
        shift = 2;
    } else {
        shift = 1;
    }

    i = 0;
    do {
        s8 idx = (s8)i;
        base->ptr0[idx] = (u32)&base->data[i << shift];
        base->ptr1[idx] = (u32)&base->data[(i + 256) << shift];
        base->ptr2[idx] = (u32)&base->data[(i + 512) << shift];
        base->ptr3[idx] = (u32)&base->data[(i + 768) << shift];
        i++;
    } while (i < 256);
}
