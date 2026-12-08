/* ROM 0x0601DFE2 */
// @func 0x0601dfe2 DECOMPILED
#include "sh2.h"

/* 17-byte descriptor in work RAM, reconstructed from the stores:
 * four flag bytes followed by four longs. The 0x8000 bias added to the
 * first two arguments comes from a literal pool entry (0x00008000). */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 f4;
    u32 f8;
    u32 f12;
    u32 f16;
} T_060A4840;

#define G_060A4840 (*(volatile T_060A4840 *)0x060A4840)
#define K_BIOS_BIAS 0x00008000u

void FUN_0601dfe2(u32 a0, u32 a1, u32 a2, u32 a3)
{
    G_060A4840.f0 = 1;
    G_060A4840.f1 = 1;
    G_060A4840.f2 = 0;
    G_060A4840.f3 = 0;
    G_060A4840.f4 = a0 + K_BIOS_BIAS;
    G_060A4840.f8 = a1 + K_BIOS_BIAS;
    G_060A4840.f12 = a2;
    G_060A4840.f16 = a3;
}
