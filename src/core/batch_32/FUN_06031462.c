/* ROM 0x06031462 */
// @func 0x06031462 DECOMPILED
#include "sh2.h"

#define G_20100063 (*(u8 *)0x20100063)
#define G_2010001F (*(u8 *)0x2010001F)
#define G_060A49BC (*(u32 *)0x060A49BC)
#define G_06000354 (*(u32 *)0x06000354)

extern u32 FUN_060315e0(u32 param);

u32 FUN_06031462(u32 *param)
{
    u32 result;
    u32 attempt_count;
    u32 lookup_result;
    u32 *work_ram_base;
    u32 *vtable;
    u32 func_ptr;
    u32 work_data;

    G_20100063 = 1;
    while ((G_20100063 & 1) != 0) {
    }
    G_20100063 = 1;

    G_2010001F = 26;
    while ((G_20100063 & 1) != 0) {
    }

    attempt_count = 0;

retry_lookup:
    work_ram_base = &G_06000354;
    vtable = (u32 *)(*work_ram_base);
    func_ptr = vtable[6];
    work_data = G_060A49BC;
    result = ((u32 (*)(u32 *, u32, u32))func_ptr)(param, attempt_count, work_data);

    if (result == 0) {
        while ((G_20100063 & 1) != 0) {
        }
        G_20100063 = 1;
        G_2010001F = 25;
        while ((G_20100063 & 1) != 0) {
        }
        result = G_060A49BC;
        return result;
    }

    result = FUN_060315e0(3);

    if (result != (u32)-9) {
        attempt_count = attempt_count + 1;
        if (attempt_count < 5) {
            goto retry_lookup;
        }
    }

    while ((G_20100063 & 1) != 0) {
    }
    G_20100063 = 1;
    G_2010001F = 25;
    while ((G_20100063 & 1) != 0) {
    }

    return result;
}
