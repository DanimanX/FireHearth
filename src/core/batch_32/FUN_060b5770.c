/* ROM 0x060B5770 */
// @func 0x060B5770 DECOMPILED
#include "sh2.h"

#define G_060C46C8 (*(u8 **)0x060C46C8)

extern s32 FUN_060b568c(u8 *pvd_buf);
extern void FUN_06055f78(void *dest, const void *src, u32 count);

/* Read ISO9660 Primary Volume Descriptor root directory extent and size. */
s32 FUN_060b5770(u32 *out_struct)
{
    u8 *pvd_root;
    u8 *out_bytes;
    s32 result;

    if ((*(u32 *)(G_060C46C8 + 0x00C4) & 1u) == 0) {
        return -2;
    }

    result = FUN_060b568c(G_060C46C8 + 0x0460);
    if (result != 0) {
        return result;
    }

    pvd_root = G_060C46C8 + 0x0460 + 0x009C;
    FUN_06055f78(out_struct, pvd_root + 6, 4);

    out_struct[0] += 0x96u;
    if ((s32)out_struct[0] < 0xA6) {
        return -3;
    }

    FUN_06055f78(&out_struct[1], pvd_root + 14, 4);
    if ((s32)out_struct[1] <= 0) {
        return -3;
    }

    out_bytes = (u8 *)out_struct;
    out_bytes[10] = 0;
    out_bytes[11] = 0x80;
    out_bytes[8] = 0;
    out_bytes[9] = 0;
    return 0;
}
