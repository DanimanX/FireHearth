/* ROM 0x06027210 */
// @func 0x06027210 DECOMPILED
#include "sh2.h"

/* Decodes bitfields from the 8-byte descriptor at 0x0609C0B0[idx] through four
 * small lookup tables (0x060A7D49..0x060A7D53), populates the 76-byte record
 * at 0x060A14E0[idx], and stores the result of FUN_060270ec into 0x0609BF5C[idx]. */
extern u32 FUN_060270ec(s8 a0, s8 a1, s8 a2, s8 a3);

#define G_TBL0_060A7D49 ((const u8 *)0x060A7D49)
#define G_TBL1_060A7D4B ((const u8 *)0x060A7D4B)
#define G_TBL2_060A7D4D ((const u8 *)0x060A7D4D)
#define G_TBL3_060A7D4F ((const u8 *)0x060A7D4F)
#define G_DESC_0609C0B0 ((u8 *)0x0609C0B0)
#define G_REC_060A14E0  ((u8 *)0x060A14E0)
#define G_OUT_0609BF5C  ((u32 *)0x0609BF5C)

void FUN_06027210(s16 idx)
{
    u8  t0[2];
    u8  t1[2];
    u8  t2[2];
    u8  t3[5];
    u8 *src;
    u8 *dst;
    u32 w0;
    u16 w4;

    t0[0] = G_TBL0_060A7D49[0];
    t0[1] = G_TBL0_060A7D49[1];

    t1[0] = G_TBL1_060A7D4B[0];
    t1[1] = G_TBL1_060A7D4B[1];

    t2[0] = G_TBL2_060A7D4D[0];
    t2[1] = G_TBL2_060A7D4D[1];

    t3[0] = G_TBL3_060A7D4F[0];
    t3[1] = G_TBL3_060A7D4F[1];
    t3[2] = G_TBL3_060A7D4F[2];
    t3[3] = G_TBL3_060A7D4F[3];
    t3[4] = G_TBL3_060A7D4F[4];

    src = G_DESC_0609C0B0 + ((s32)idx * 8);
    dst = G_REC_060A14E0 + (s16)(idx * 76);

    *(u8 *)(dst + 0) = 1;

    w0 = *(u32 *)(src + 0);
    *(u8 *)(dst + 1) = t0[(w0 >> 16) & 1];

    w4 = *(u16 *)(src + 4);
    *(u8 *)(dst + 2) = t1[(w4 >> 15) & 1];
    *(u8 *)(dst + 8) = t2[(w4 >> 14) & 1];
    *(u8 *)(dst + 5) = t3[(w0 >> 20) & 7];

    G_OUT_0609BF5C[idx] = FUN_060270ec(
        *(s8 *)(dst + 1),
        *(s8 *)(dst + 5),
        *(s8 *)(dst + 8),
        *(s8 *)(dst + 2)
    );
}
