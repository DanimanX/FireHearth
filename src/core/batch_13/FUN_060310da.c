/* ROM 0x060310DA */
// @func 0x060310DA DECOMPILED
#include "sh2.h"

typedef s32 (*T_fn)(u32 a, s32 b, u8 *buf);

#define G_06000354 (*(volatile u32 *)0x06000354)
#define G_060A49BC (*(volatile u32 *)0x060A49BC)

/* Calls entry 3 (offset 0xC) of the vtable whose address is stored at
 * 0x06000354 with (*(u32 *)0x060A49BC, 0, 24-byte stack buffer). Returns
 * -1 when that call reports 2, 0 otherwise. */
s32 FUN_060310da(void)
{
    u8 buf[24];
    T_fn fn = (T_fn)(*(volatile u32 *)(G_06000354 + 12));

    if (fn(G_060A49BC, 0, buf) == 2)
        return -1;
    return 0;
}
