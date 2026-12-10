/* ROM 0x0602C346 */
// @func 0x0602C346 DECOMPILED
#include "sh2.h"

extern u32 FUN_0602c9e4(u8 id);
extern s32 FUN_060b4814(u32 name_ptr);
extern s32 FUN_060b4bb6(s32 fd, s32 offset, u32 dst, s32 size);
extern void FUN_06006e04(const char *fmt, u32 name_ptr);

#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_0609D134 (*(volatile s16 *)0x0609D134)
#define G_0606B700 ((volatile u32 *)0x0606B700)

/* Looks up sound bank entry id in the 96-byte-stride table at 0x06069EA0
 * indexed by 0x0609D134, loads the corresponding file into uncached SCSP RAM
 * (0x25A00000), and records trace markers in 0x060A6CE8. */
u32 FUN_0602c346(u8 id)
{
    u8 idx;
    u32 entry;
    u32 name_ptr;
    u32 slot_ptr;
    u32 dst;
    s32 fd;
    s32 rc;

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x0003016FUL;

    entry = 0x06069EA0UL + (u32)((s32)G_0609D134 * 96);

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x00030173UL;

    while (*(volatile u8 *)entry != id) {
        entry += 8UL;
        idx = G_0607AF8C;
        G_0607AF8C = (u8)(idx + 1U);
        G_060A6CE8[idx] = 0x00030174UL;
    }

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x00030175UL;

    name_ptr = G_0606B700[*(volatile u8 *)(entry + 4)];
    slot_ptr = FUN_0602c9e4(id);

    if (slot_ptr != 0UL) {
        dst = 0x25A00000UL + (*(volatile u32 *)slot_ptr & 0x000FFFFFUL);

        idx = G_0607AF8C;
        G_0607AF8C = (u8)(idx + 1U);
        G_060A6CE8[idx] = 0x0003017CUL;

        fd = FUN_060b4814(name_ptr);
        if (fd < 0) {
            FUN_06006e04((const char *)0x060A7DF0UL, name_ptr);
        }

        idx = G_0607AF8C;
        G_0607AF8C = (u8)(idx + 1U);
        G_060A6CE8[idx] = 0x0003017FUL;

        idx = G_0607AF8C;
        G_0607AF8C = (u8)(idx + 1U);
        G_060A6CE8[idx] = 0x00030185UL;

        rc = FUN_060b4bb6(fd, 0, dst, -1);
        if (rc < 0) {
            idx = G_0607AF8C;
            G_0607AF8C = (u8)(idx + 1U);
            G_060A6CE8[idx] = 0x00030187UL;
            FUN_06006e04((const char *)0x060A7E14UL, name_ptr);
        }
    }

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x0003018CUL;

    return slot_ptr;
}
