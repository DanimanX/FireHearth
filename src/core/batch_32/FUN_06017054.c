/* ROM 0x06017054 */
// @func 0x06017054 DECOMPILED
#include "sh2.h"

#define G_060A481C (*(u8 **)0x060A481C)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_0605DA2C ((s8 *)0x0605DA2C)

void FUN_06017054(u32 flag)
{
    u8 *base_ptr;
    s32 val;
    s32 idx;
    s8 *row;

    base_ptr = G_060A481C;
    val = (s8)base_ptr[0xFB];
    idx = G_060BFC4A[(s8)(val * 10)];
    row = &G_0605DA2C[val * 8];

    if (!flag) {
        base_ptr[0x8A] = row[idx * 2];
    } else {
        base_ptr[0x8A] = row[idx * 2 + 1];
    }
}
